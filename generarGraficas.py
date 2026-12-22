import pandas as pd
import matplotlib.pyplot as plt
try:
    df = pd.read_csv("resultados_experimentos.csv")
except FileNotFoundError:
    print("❌ No se encuentra 'resultados_experimentos.csv'. Ejecuta primero ./GRAFOS_LONDRES")
    exit()

df['Ruta'] = df['Origen'] + " -> " + df['Destino']

plt.figure(figsize=(11, 5))
barras1 = plt.barh(df['Ruta'], df['Tiempo_min'], color='#3498db', height=0.5)
plt.xlabel('Tiempo Estimado (Minutos)', fontsize=11, fontweight='bold')
plt.ylabel('Rutas', fontsize=11, fontweight='bold')
plt.title('Comparativa de Tiempo de Viaje entre Estadios y Monumentos', fontsize=13, fontweight='bold')
plt.grid(axis='x', linestyle='--', alpha=0.6)
plt.bar_label(barras1, fmt='%.1f min', padding=5, fontweight='bold')
plt.tight_layout()
plt.savefig('grafica_tiempos.png', dpi=300)
plt.close()
print("✅ Gráfica 'grafica_tiempos.png' guardada con éxito.")



plt.figure(figsize=(11, 5))
barras2 = plt.barh(df['Ruta'], df['Distancia_km'], color='#e74c3c', height=0.5)
plt.xlabel('Distancia Recorrida (km)', fontsize=11, fontweight='bold')
plt.ylabel('Rutas', fontsize=11, fontweight='bold')
plt.title('Comparativa de Distancia Recorrida entre Estadios y Monumentos', fontsize=13, fontweight='bold')
plt.grid(axis='x', linestyle='--', alpha=0.6)
plt.bar_label(barras2, fmt='%.1f km', padding=5, fontweight='bold')
plt.tight_layout()
plt.savefig('grafica_distancias.png', dpi=300)
plt.close()
print("✅ Gráfica 'grafica_distancias.png' guardada con éxito.")
