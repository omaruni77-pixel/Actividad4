#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <limits>
#include <algorithm>
#include <chrono> // Para medir el tiempo de ejecución en nanosegundos

using namespace std;
using namespace std::chrono;

// Estructura para almacenar información del nodo
struct Node {
    long long id; //identificador
    double lat; //latitud 
    double lon; //longitud
};

// Estructura para almacenar cada arista (calle)
struct Edge {
    long long target;
    double length;       // Distancia en metros
    double travel_time;  // Tiempo en segundos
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
    cout << "✅ ¡Grafo de Londres cargado con éxito en memoria!" << endl;
}

// 2. Algoritmo de Dijkstra (Optimizado con Cola de Prioridad)
//Hemos mejorada la salida para que salga en minutos y segundos
//Además, calculamos la distancia total
void dijkstra(long long start_node, long long end_node, const string& nombre_origen = "Origen", const string& nombre_destino = "Destino") {
    
    auto inicio_cpu = chrono::high_resolution_clock::now(); // El inico de medición del tiempo de ejecución
    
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
        cout << "❌ No existe un camino entre los nodos seleccionados." << endl;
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
    
    auto fin_cpu = chrono::high_resolution_clock::now();
    double tiempo_cpu_ms = chrono::duration<double, milli>(fin_cpu - inicio_cpu).count();
    
    // Formatear el tiempo acumulado (segundos -> minutos y segundos)
    int total_segundos = static_cast<int>(dist[end_node]);
    int minutos = total_segundos / 60;
    int segundos = total_segundos % 60;

    // Imprimir informe elegante
    cout << "\n==================================================" << endl;
    cout << "🚗 INFORME DE RUTA ÓPTIMA (DIJKSTRA)" << endl;
    cout << "==================================================" << endl;
    cout << "📍 Origen:  " << nombre_origen << endl;
    cout << "🏁 Destino: " << nombre_destino << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "⏱️  Tiempo estimado:  " << minutos << " min " << segundos << " s" << endl;
    cout << "📏 Distancia total:  " << (distancia_total_m / 1000.0) << " km (" << static_cast<int>(distancia_total_m) << " m)" << endl;
    cout << "🚦 Intersecciones:   " << path.size() << " nodos" << endl;
    cout << "==================================================" << endl;

    // Guardar coordenadas
    ofstream out("ruta_calculada.txt");
    for (long long id : path) {
        out << nodes[id].lat << "," << nodes[id].lon << "\n";
    }
    out.close();
    cout << "💾 Coordenadas guardadas en 'ruta_calculada.txt'\n" << endl;
    
    ofstream csv("resultados_experimentos.csv", ios::app);
    if (csv.is_open()) {
		csv << nombre_origen<< ", " << nombre_destino << ", "
		<< (dist[end_node] / 60.0) << ", " << (distancia_total_m / 1000.0) << ", "
		<< nodos_explorados << ", " << tiempo_cpu_ms << "\n";
	}
    
}

int main() {
    // Cargar la red de carreteras
    cargarGrafo("london.graph");
    
    ofstream csv("resultados_experimentos.csv");
    if (csv.is_open()) {
		csv << "Origen, Destino, Tiempo_min, Distancia_km, Nodos_explorados, Tiempo_CPU_ms\n";
		csv.close();
	}

    // IDs de prueba extraídos de london_pois.json:
    
    long long wembley = 1770721450; 
    long long big_ben = 107751;   
    long long emirates = 279624861;
    long long stamford = 3946099602;
    long long tower_bridge = 130203011;
    long long london_stadium = 5941334216;

    dijkstra(wembley, big_ben, "Wembley Stadium", "Big Ben & Westminster");
    dijkstra(emirates, tower_bridge, "Emirates Stadium", "Tower Bridge");
    dijkstra(stamford, big_ben, "Stamford Bridge", "Big Ben");
    dijkstra(london_stadium, wembley, "London Stadium", "Wembley Stadium");
    dijkstra(emirates, stamford, "Emirates Stadium", "Stamford Bridge");
    
    cout << "✅ PRUEBAS COMPLETADAS Y EXPORTADAS A 'resultados_experimentos.csv'" << endl; 
    
    return 0;
}
