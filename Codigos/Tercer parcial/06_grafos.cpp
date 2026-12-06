#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Grafo {
private:
    int numVertices;
    vector<vector<int>> listaAdy;

    void dfsAux(int v, vector<bool>& visitado) const {
        visitado[v] = true;
        cout << v << " ";
        for (int vecino : listaAdy[v]) {
            if (!visitado[vecino]) {
                dfsAux(vecino, visitado);
            }
        }
    }

public:
    Grafo(int n) : numVertices(n), listaAdy(n) {}

    // Arista bidireccional (grafo no dirigido)
    void agregarArista(int u, int v) {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            listaAdy[u].push_back(v);
            listaAdy[v].push_back(u);
        }
    }

    void mostrar() const {
        cout << "--- Lista de Adyacencia (Grafo No Dirigido) ---\n";
        for (int i = 0; i < numVertices; ++i) {
            cout << "Vertice " << i << ": ";
            for (int v : listaAdy[i]) cout << v << " -> ";
            cout << "NULL\n";
        }
    }

    // Recorrido en anchura (BFS)
    void bfs(int inicio) const {
        vector<bool> visitado(numVertices, false);
        queue<int> cola;
        visitado[inicio] = true;
        cola.push(inicio);

        cout << "BFS desde " << inicio << ": ";
        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();
            cout << actual << " ";
            for (int vecino : listaAdy[actual]) {
                if (!visitado[vecino]) {
                    visitado[vecino] = true;
                    cola.push(vecino);
                }
            }
        }
        cout << "\n";
    }

    // Recorrido en profundidad (DFS)
    void dfs(int inicio) const {
        vector<bool> visitado(numVertices, false);
        cout << "DFS desde " << inicio << ": ";
        dfsAux(inicio, visitado);
        cout << "\n";
    }
};

int main() {
    Grafo g(6);
    g.agregarArista(0, 1);
    g.agregarArista(0, 2);
    g.agregarArista(1, 3);
    g.agregarArista(1, 4);
    g.agregarArista(2, 5);
    g.agregarArista(4, 5);

    g.mostrar();
    g.bfs(0);
    g.dfs(0);
    return 0;
}
