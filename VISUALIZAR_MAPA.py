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
    print(
        "❌ Error: No se encuentra 'ruta_calculada.txt'. Ejecuta primero tu programa en C++."
    )
    exit()

# 2. Cargar los Puntos de Interés (Estadios y Monumentos)
with open("london_pois.json", "r", encoding="utf-8") as f:
    pois = json.load(f)

# 3. Crear el mapa interactivo centrado en la ruta
centro_lat = (
    coordenadas_ruta[len(coordenadas_ruta) // 2][0] if coordenadas_ruta else 51.5074
)
centro_lon = (
    coordenadas_ruta[len(coordenadas_ruta) // 2][1] if coordenadas_ruta else -0.1278
)
mapa = folium.Map(
    location=[centro_lat, centro_lon],
    zoom_start=12,
    tiles="OpenStreetMap"
)

# 4. Dibujar la ruta trazada por Dijkstra
if coordenadas_ruta:
    folium.PolyLine(
        coordenadas_ruta,
        color="#1E90FF",
        weight=6,
        opacity=0.85,
        tooltip="Ruta Óptima (Dijkstra)"
    ).add_to(mapa)

    # Marcador verde en el Origen con botón Street View
    lat_init, lon_init = coordenadas_ruta[0]
    sv_init = f"https://www.google.com/maps/@?api=1&map_action=pano&viewpoint={lat_init},{lon_init}"
    popup_init = f"""
    <div style="font-family: Arial, sans-serif; text-align: center; min-width: 170px;">
        <h4 style="margin: 5px 0; color: #2E7D32;">🏁 INICIO DE RUTA</h4>
        <a href="{sv_init}" target="_blank" style="display: inline-block; padding: 6px 10px; background-color: #4CAF50; color: white; text-decoration: none; border-radius: 4px; font-weight: bold; font-size: 12px; margin-top: 5px;">
            📸 Ver en Street View
        </a>
    </div>
    """
    folium.Marker(
        [lat_init, lon_init],
        popup=folium.Popup(popup_init, max_width=250),
        icon=folium.Icon(color="green", icon="play", prefix="fa")
    ).add_to(mapa)

    # Marcador rojo en el Destino con botón Street View
    lat_end, lon_end = coordenadas_ruta[-1]
    sv_end = f"https://www.google.com/maps/@?api=1&map_action=pano&viewpoint={lat_end},{lon_end}"
    popup_end = f"""
    <div style="font-family: Arial, sans-serif; text-align: center; min-width: 170px;">
        <h4 style="margin: 5px 0; color: #C62828;">🎯 DESTINO</h4>
        <a href="{sv_end}" target="_blank" style="display: inline-block; padding: 6px 10px; background-color: #F44336; color: white; text-decoration: none; border-radius: 4px; font-weight: bold; font-size: 12px; margin-top: 5px;">
            📸 Ver en Street View
        </a>
    </div>
    """
    folium.Marker(
        [lat_end, lon_end],
        popup=folium.Popup(popup_end, max_width=250),
        icon=folium.Icon(color="red", icon="flag", prefix="fa")
    ).add_to(mapa)

# 5. Añadir marcadores púrpuras para los POIs con enlace a Street View
for name, info in pois.items():
    nombre_legible = name.replace("_", " ")
    lat, lon = info["lat"], info["lon"]
    sv_poi = (
        f"https://www.google.com/maps/@?api=1&map_action=pano&viewpoint={lat},{lon}"
    )

    popup_poi = f"""
    <div style="font-family: Arial, sans-serif; min-width: 160px; text-align: center;">
        <b style="font-size: 13px;">{nombre_legible}</b><br>
        <span style="font-size: 11px; color: #666;">Node ID: <code>{info['node_id']}</code></span><br><br>
        <a href="{sv_poi}" target="_blank" style="display: inline-block; padding: 5px 10px; background-color: #4285F4; color: white; text-decoration: none; border-radius: 4px; font-size: 11px; font-weight: bold;">
            📸 Abrir Street View
        </a>
    </div>
    """

    folium.CircleMarker(
        location=[lat, lon],
        radius=7,
        color="#8A2BE2",
        fill=True,
        fill_color="#8A2BE2",
        fill_opacity=0.9,
        popup=folium.Popup(popup_poi, max_width=250)
    ).add_to(mapa)

# 6. Guardar el resultado
mapa.save("mapa_londres.html")
print("✅ ¡Mapa interactivo actualizado con botones a Google Street View!")