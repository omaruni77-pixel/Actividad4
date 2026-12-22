import os

print("--- 1. Descargando datos y generando london.graph ---")
os.system("python3 GRAFOS_LONDRES.py")


print("\n--- 2. Compilando y ejecutando programa C++ ---")
os.system("g++ -O3 GRAFOS_LONDRES.cpp -o GRAFOS_LONDRES && ./GRAFOS_LONDRES")

print("\n--- 3. Generando mapa interactivo HTML ---")
os.system("python3 VISUALIZAR_MAPA.py")

print("\n--- 4. Generando gráficas de resultados ---")
os.system("python3 generarGraficas.py")

print("\n==================================================")
print("✅ ¡EJECUCIÓN COMPLETADA CON ÉXITO!")
print("==================================================")
