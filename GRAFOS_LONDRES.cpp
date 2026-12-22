#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <limits>
#include <algorithm>
#include <string>
#include <chrono> // Medición precisa de tiempo de CPU

using namespace std;

// Estructura para almacenar información del nodo (intersección)
struct Node {
    long long id; // identificador
    double lat;   // latitud
    double lon;   // longitud
};

// Estructura para almacenar cada arista (calle)
struct Edge {
    long long target;
    double length;       // Distancia en metros
    double travel_time;  // Tiempo en segundos
};

// Estructura para representar los Puntos de Interés en el menú
struct POI {
    string nombre;
    long long node_id;
};

// Grafo mediante Lista de Adyacencia
unordered_map<long long, vector<Edge>> adj;
unordered_map<long long, Node> nodes;

// 1. Función para cargar el fichero london.graph
void cargarGrafo(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "❌ Error al abrir el archivo " << filename << ". Revisa que esté en la misma carpeta." << endl;
        return;
    }

    int num_nodes, num_edges;
    file >> num_nodes >> num_edges;
    cout << "📂 Cargando " << num_nodes << " nodos y " << num_edges << " aristas desde '" << filename << "'..." << endl;

    // Cargar Nodos
    for (int i = 0; i < num_nodes; ++i) {
        long long id;
        double lat, lon;
        file >> id >> lat >> lon;
        nodes[id] = {id, lat, lon};
    }

    // Cargar Aristas
    for (int i = 0; i < num_edges; ++i) {
        long long u, v;
        double length, travel_time;
        file >> u >> v >> length >> travel_time;
        adj[u].push_back({v, length, travel_time});
    }

    file.close();
    cout << "✅ ¡Grafo de Londres cargado con éxito en memoria!\n" << endl;
}

// 2. Algoritmo de Dijkstra con Salida Formateada y Medición de Rendimiento
void dijkstra(long long start_node, long long end_node, const string& nombre_origen, const string& nombre_destino) {
    
    // Inicio de la medición del tiempo de CPU del algoritmo
    auto inicio_cpu = chrono::high_resolution_clock::now();

    unordered_map<long long, double> dist;
    unordered_map<long long, long long> parent;

    for (const auto& pair : nodes) {
        dist[pair.first] = numeric_limits<double>::infinity();
    }

    priority_queue<pair<double, long long>, vector<pair<double, long long>>, greater<pair<double, long long>>> pq;

    dist[start_node] = 0.0;
    pq.push({0.0, start_node});

    int nodos_explorados = 0;
    
    while (!pq.empty()) {
        auto [tiempo_actual, u] = pq.top();
        pq.pop();

        nodos_explorados++;
        
        if (tiempo_actual > dist[u]) continue;
        if (u == end_node) break;

        for (const auto& edge : adj[u]) {
            if (dist[u] + edge.travel_time < dist[edge.target]) {
                dist[edge.target] = dist[u] + edge.travel_time;
                parent[edge.target] = u;
                pq.push({dist[edge.target], edge.target});
            }
        }
    }

    if (dist[end_node] == numeric_limits<double>::infinity()) {
        cout << "\n❌ No existe un camino entre los nodos seleccionados." << endl;
        return;
    }

    // Reconstruir camino
    vector<long long> path;
    for (long long at = end_node; at != start_node; at = parent[at]) {
        path.push_back(at);
    }
    path.push_back(start_node);
    reverse(path.begin(), path.end());

    // Calcular la distancia total en metros acumulando las aristas del trayecto
    double distancia_total_m = 0.0;
    for (size_t i = 0; i < path.size() - 1; ++i) {
        long long u = path[i];
        long long v = path[i + 1];
        for (const auto& edge : adj[u]) {
            if (edge.target == v) {
                distancia_total_m += edge.length;
                break;
            }
        }
    }

    // Fin de medición de tiempo CPU (excluyendo el tiempo de impresión/escritura)
    auto fin_cpu = chrono::high_resolution_clock::now();
    double tiempo_cpu_ms = chrono::duration<double, milli>(fin_cpu - inicio_cpu).count();
    
    // Formatear tiempo de viaje
    int total_segundos = static_cast<int>(dist[end_node]);
    int minutos = total_segundos / 60;
    int segundos = total_segundos % 60;

    // Imprimir informe elegante por pantalla
    cout << "\n==================================================" << endl;
    cout << "🚗 INFORME DE RUTA ÓPTIMA (DIJKSTRA)" << endl;
    cout << "==================================================" << endl;
    cout << "📍 Origen:          " << nombre_origen << endl;
    cout << "🏁 Destino:         " << nombre_destino << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "⏱️  Tiempo estimado:  " << minutos << " min " << segundos << " s" << endl;
    cout << "📏 Distancia total:  " << (distancia_total_m / 1000.0) << " km (" << static_cast<int>(distancia_total_m) << " m)" << endl;
    cout << "🚦 Intersecciones:   " << path.size() << " nodos" << endl;
    cout << "🔍 Nodos explorados: " << nodos_explorados << " nodos" << endl;
    cout << "⚡ Tiempo CPU:       " << tiempo_cpu_ms << " ms" << endl;
    cout << "==================================================" << endl;

    // Guardar fila de datos en resultados_experimentos.csv (modo append)
    ofstream csv("resultados_experimentos.csv", ios::app);
    if (csv.is_open()) {
        csv << "\"" << nombre_origen << "\",\"" << nombre_destino << "\","
            << (dist[end_node] / 60.0) << ","
            << (distancia_total_m / 1000.0) << ","
            << nodos_explorados << ","
            << tiempo_cpu_ms << "\n";
        csv.close();
    }

    // Guardar coordenadas para el script Python (HTML)
    ofstream out("ruta_calculada.txt");
    for (long long id : path) {
        out << nodes[id].lat << "," << nodes[id].lon << "\n";
    }
    out.close();
    cout << "💾 Coordenadas guardadas en 'ruta_calculada.txt'\n" << endl;
}

int main() {
    // 1. Cargar el mapa en memoria
    cargarGrafo("london.graph");

    // Inicializar cabecera del CSV de experimentos (sobrescribe si existía)
    ofstream csv("resultados_experimentos.csv");
    if (csv.is_open()) {
        csv << "Origen,Destino,Tiempo_min,Distancia_km,Nodos_explorados,Tiempo_CPU_ms\n";
        csv.close();
    }

    // 2. Definir el catálogo de Puntos de Interés
    vector<POI> lista_pois = {
        {"Wembley Stadium", 1770721450LL},
        {"Emirates Stadium (Arsenal)", 279624861LL},
        {"Tottenham Hotspur Stadium", 43679852LL},
        {"Stamford Bridge (Chelsea)", 3946099602LL},
        {"Craven Cottage (Fulham)", 20917302LL},
        {"London Stadium (West Ham)", 5941334216LL},
        {"Big Ben & Westminster Abbey", 107751LL},
        {"Tower Bridge", 130203011LL},
        {"St. Paul's Cathedral", 1678452797LL},
        {"British Museum", 14791182LL},
        {"London Eye", 12354833LL},
        {"Buckingham Palace", 1270370717LL},
        {"Camden Market", 6638904940LL},
        {"Tower of London", 1683542642LL},
        {"Gods Brand", 27574386LL},
        {"Sky Garden", 5227220848LL},
        {"Notting Hill", 254753898LL},
        {"Piccadilly Circus", 1493458889LL},
        {"Trafalgar Square", 9512922LL},
        {"Oxford Street", 14319763848LL},
        {"King's Cross Station", 415961258LL}
    };

    int opcion_origen, opcion_destino;
    bool ejecutando = true;

    while (ejecutando) {
        cout << "==================================================" << endl;
        cout << "   🗺️  SISTEMA DE NAVEGACIÓN URBANA - LONDRES     " << endl;
        cout << "==================================================" << endl;
        
        for (size_t i = 0; i < lista_pois.size(); ++i) {
            cout << "  [" << (i + 1) << "] " << lista_pois[i].nombre << endl;
        }
        cout << "  [0] Salir del programa" << endl;
        cout << "--------------------------------------------------" << endl;
        
        cout << "👉 Selecciona el número de ORIGEN: ";
        cin >> opcion_origen;

        if (opcion_origen == 0) {
            cout << "\n¡Saliendo del navegador! Hasta pronto. 👋\n" << endl;
            break;
        }

        if (opcion_origen < 1 || opcion_origen > static_cast<int>(lista_pois.size())) {
            cout << "❌ Opción de origen no válida. Inténtalo de nuevo.\n" << endl;
            continue;
        }

        cout << "👉 Selecciona el número de DESTINO: ";
        cin >> opcion_destino;

        if (opcion_destino < 1 || opcion_destino > static_cast<int>(lista_pois.size())) {
            cout << "❌ Opción de destino no válida. Inténtalo de nuevo.\n" << endl;
            continue;
        }

        POI origen = lista_pois[opcion_origen - 1];
        POI destino = lista_pois[opcion_destino - 1];

        // Ejecutar Dijkstra con los puntos seleccionados
        dijkstra(origen.node_id, destino.node_id, origen.nombre, destino.nombre);

        cout << "¿Quieres calcular otra ruta? (1: Sí / 0: Salir): ";
        int resp;
        cin >> resp;
        if (resp == 0) {
            ejecutando = false;
            cout << "\n¡Programa finalizado! 👋\n" << endl;
        }
        cout << endl;
    }

    return 0;
}
