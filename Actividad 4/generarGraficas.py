import pandas as pd
import matplotlib.pyplot as plt

try:
    df = pd.read_csv("resultados_experimentos.csv")
    except FileNotFoundError:
        print("❌ AÑADO ESTO: No se encuentra 'resultados\_experimentos.csv'. Ejecuta primero ./dijkstra")
        exit()

df['Ruta'] = df['Origen'] + " -> " + df['Destino'] 

	# Gráfica 1 - Tiempo de viaje en minutos

plt.figure(figsize=(10, 5))
plt.barh(df['Ruta'], df['Tiempo\_min'], color='skyblue')
plt.xlabel('Tiempo Estimado (Minutos)')
plt.ylabel('Ruta')
plt.title('Comparativa de Tiempo de Viaje entre Estadios y Monumentos')
plt.tight_layout()
plt.savefig('grafica_tiempos.png')
print("✅ Grafica 'grafica_tiempos.png' guardada con éxito.")

	# Gráfica 2 - Distancia en kilométros

plt.figure(figsize=(10, 5))
plt.barh(df['Ruta'], df['Distancia_km'], color='salmon')
plt.xlabel('Distancia Recorrida (km)')
plt.ylabel('Ruta')
plt.title('Comparativa de Distancia Recorrida')
plt.tight_layout()
plt.savefig('grafica_distancias.png')
print("✅ Grafica 'grafica_distancias.png' guardada con éxito.")
