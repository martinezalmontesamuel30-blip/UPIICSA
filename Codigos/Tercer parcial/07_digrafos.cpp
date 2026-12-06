#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

struct Arista {
    int destino;
    int peso;
};

class Digrafo {
private:
    int n;
    vector<vector<Arista>> ady;

    void dfsAux(int u, vector<bool>& visitado) const {
        visitado[u] = true;
        cout << u << " ";
        for (const auto& a : ady[u]) {
            if (!visitado[a.destino]) dfsAux(a.destino, visitado);
        }
    }

public:
    Digrafo(int vertices) : n(vertices), ady(vertices) {}

    // Arista dirigida u -> v con peso
    void agregarArista(int u, int v, int peso = 1) {
        if (u >= 0 && u < n && v >= 0 && v < n) {
            ady[u].push_back({v, peso});
        }
    }

    void mostrarGrados() const {
        vector<int> gradoEntrada(n, 0);
        for (int u = 0; u < n; ++u) {
            for (const auto& a : ady[u]) gradoEntrada[a.destino]++;
        }
        cout << "--- Digrafo (Grados de Entrada y Salida) ---\n";
        for (int i = 0; i < n; ++i) {
            cout << "Nodo " << i << " | Entrada: " << gradoEntrada[i]
                 << " | Salida: " << ady[i].size() << " -> ";
            for (const auto& a : ady[i]) {
                cout << "(" << a.destino << ", w=" << a.peso << ") ";
            }
            cout << "\n";
        }
    }

    void dfs(int inicio) const {
        vector<bool> visitado(n, false);
        cout << "DFS dirigido desde " << inicio << ": ";
        dfsAux(inicio, visitado);
        cout << "\n";
    }

    // Camino mas corto con Dijkstra
    void dijkstra(int origen) const {
        const int INF = numeric_limits<int>::max();
        vector<int> dist(n, INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[origen] = 0;
        pq.push({0, origen});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;

            for (const auto& a : ady[u]) {
                if (dist[u] + a.peso < dist[a.destino]) {
                    dist[a.destino] = dist[u] + a.peso;
                    pq.push({dist[a.destino], a.destino});
                }
            }
        }

        cout << "Distancias minimas desde " << origen << ":\n";
        for (int i = 0; i < n; ++i) {
            cout << "  -> Nodo " << i << ": ";
            if (dist[i] == INF) cout << "Inalcanzable\n";
            else cout << dist[i] << "\n";
        }
    }
};

int main() {
    Digrafo dg(5);
    dg.agregarArista(0, 1, 4);
    dg.agregarArista(0, 2, 1);
    dg.agregarArista(2, 1, 2);
    dg.agregarArista(1, 3, 1);
    dg.agregarArista(2, 3, 5);
    dg.agregarArista(3, 4, 3);

    dg.mostrarGrados();
    dg.dfs(0);
    dg.dijkstra(0);
    return 0;
}
