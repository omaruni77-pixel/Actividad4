import osmnx as ox
import networkx as nx
import json
import warnings

# Silenciar advertencias secundarias en la consola
warnings.filterwarnings('ignore')


# 1. Delimitar la zona de Londres (Bounding Box)
# Cubre desde Tottenham (Norte) hasta Fulham/Chelsea (Sur) y West Ham (Este)
NORTH = 51.61  # Norte de Tottenham Hotspur Stadium
SOUTH = 51.46  # Stamford Bridge / Craven Cottage
EAST = 0.01  # Este del London Stadium (West Ham)
WEST = -0.29 # Wembley (Estadio Selección Inglesa)

print("Descargando la red viaria de Londres desde OpenStreetMap...")

# Descargar grafo de carreteras transitables en coche
try:
    G = ox.graph_from_bbox(bbox=(WEST, SOUTH, EAST, NORTH), network_type='drive')
except TypeError:
    G = ox.graph_from_bbox(WEST, SOUTH, EAST, NORTH, network_type='drive')

print("Calculando velocidades y tiempos estimados de recorrido...")
G = ox.add_edge_speeds(G)
G = ox.add_edge_travel_times(G)

# 2. Ubicación GPS de Estadios de la Premier League y Monumentos
pois = {
    "Wembley_Stadium": (51.5560, -0.2796), #Catedral del fútbol
    "Emirates_Stadium": (51.5549, -0.1084),
    "Tottenham_Hotspur_Stadium": (51.6042, -0.0662),
    "Stamford_Bridge": (51.4816, -0.1910),
    "Craven_Cottage": (51.4749, -0.2216),
    "London_Stadium": (51.5387, -0.0166),
    "Big_Ben_Westminster_Abbey": (51.5007, -0.1246), #están en las mismas coordenadas
    "Tower_Bridge": (51.5055, -0.0754),
    "St_Pauls_Cathedral": (51.5138, -0.0984),
    "British_Museum": (51.5194, -0.1270),
    "London_Eye": (51.5033, -0.1195),
    "Buckingham_Palace": (51.5014, -0.1419),
    "Camden_Market": (51.5416, -0.1458),
    "Tower_of_London": (51.5081,-0.0759),
    "Gods_Brand": (51.5548927,-0.1496958),
    "Sky_Garden": (51.5112422,-0.0861296),
    "Notting_Hill": (51.5169,-0.2120705),
    "Piccadilly_Circus": (51.5098,-0.1369),
    "Trafalgar_Square": (51.5080,-0.1293),
    "Oxford_Street": (51.5152,-0.1446),
    "Kings_Cross_Station": (51.5320, -0.1239)
}

# Mapear cada punto de interés al nodo más cercano de la red de calles
poi_nodes = {}
for name, (lat, lon) in pois.items():
    nearest_node = ox.distance.nearest_nodes(G, X=lon, Y=lat)
    poi_nodes[name] = {
        "lat": lat,
        "lon": lon,
        "node_id": nearest_node
    }

print("\n--- Identificadores de Nodos para el Programa C++ ---")
for name, info in poi_nodes.items():
    print(f"{name:30s} -> Node ID: {info['node_id']}")

# Guardar los POIs en un archivo JSON de consulta
with open("london_pois.json", "w", encoding="utf-8") as f:
    json.dump(poi_nodes, f, indent=4)

# 3. Exportar el Grafo a Fichero Plano (.graph)
# Formato compatible para lectura sencilla en C++:
# Línea 1: NUM_NODOS NUM_ARISTAS
# Bloque Nodos:  id_nodo latitud longitud
# Bloque Aristas: id_origen id_destino distancia_m tiempo_seg
nodes_list = list(G.nodes(data=True))
edges_list = list(G.edges(data=True))

print(
    f"\nGenerando 'london.graph' ({len(nodes_list)} nodos, {len(edges_list)} aristas)..."
)

with open("london.graph", "w", encoding="utf-8") as f:
    # Encabezado
    f.write(f"{len(nodes_list)} {len(edges_list)}\n")

    # Escribir Nodos
    for node_id, data in nodes_list:
        lat = data.get('y', 0.0)
        lon = data.get('x', 0.0)
        f.write(f"{node_id} {lat:.6f} {lon:.6f}\n")

    # Escribir Aristas
    for u, v, data in edges_list:
        length = data.get('length', 1.0)  # Distancia en metros
        travel_time = data.get('travel_time', length / 10.0)  # Tiempo en segundos
        f.write(f"{u} {v} {length:.2f} {travel_time:.2f}\n")

print("✅ ¡Ficheros 'london.graph' y 'london_pois.json' generados con éxito!")