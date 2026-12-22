import json
import folium

# 1. Leer las coordenadas del trayecto generadas por C++
coordenadas_ruta = []
try:
    with open("ruta_calculada.txt", "r", encoding="utf-8") as f:
        for line in f:
            if line.strip():
                lat, lon = map(float, line.strip().split(","))
                coordenadas_ruta.append((lat, lon))
except FileNotFoundError:
    print("❌ Error: No se encuentra 'ruta_calculada.txt'. Ejecuta primero tu programa en C++.")
    exit()

# 2. Cargar los Puntos de Interés (Estadios y Monumentos)
with open("london_pois.json", "r", encoding="utf-8") as f:
    pois = json.load(f)

# 3. Crear el mapa interactivo centrado en Londres
centro_lat = coordenadas_ruta[0][0] if coordenadas_ruta else 51.5074
centro_lon = coordenadas_ruta[0][1] if coordenadas_ruta else -0.1278
mapa = folium.Map(location=[centro_lat, centro_lon], zoom_start=12, tiles="OpenStreetMap")

# 4. Dibujar la ruta trazada por Dijkstra
if coordenadas_ruta:
    folium.PolyLine(
        coordenadas_ruta,
        color="#1E90FF",
        weight=6,
        opacity=0.85,
        tooltip="Ruta Óptima (Dijkstra)"
    ).add_to(mapa)

    # Marcador verde en el Origen
    folium.Marker(
        coordenadas_ruta[0],
        popup="<b>🏁 INICIO DE RUTA</b>",
        icon=folium.Icon(color="green", icon="play", prefix="fa")
    ).add_to(mapa)

    # Marcador rojo en el Destino
    folium.Marker(
        coordenadas_ruta[-1],
        popup="<b>🎯 DESTINO</b>",
        icon=folium.Icon(color="red", icon="flag", prefix="fa")
    ).add_to(mapa)

# 5. Añadir marcadores púrpuras para todos los demás lugares clave
for name, info in pois.items():
    nombre_legible = name.replace("_", " ")
    folium.CircleMarker(
        location=[info["lat"], info["lon"]],
        radius=6,
        color="#8A2BE2",
        fill=True,
        fill_color="#8A2BE2",
        fill_opacity=0.9,
        popup=f"<b>{nombre_legible}</b><br>ID Nodo: <code>{info['node_id']}</code>"
    ).add_to(mapa)

# 6. Guardar el resultado
mapa.save("mapa_londres.html")
print("✅ ¡Mapa interactivo generado con éxito en 'mapa_londres.html'!")
print("🌐 Haz doble clic sobre 'mapa_londres.html' para abrirlo en tu navegador (Chrome/Firefox).")