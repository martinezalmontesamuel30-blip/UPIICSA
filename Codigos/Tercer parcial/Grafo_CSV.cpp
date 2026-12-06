#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

struct Grafo {
    int nodos;
    vector<pair<int, int> > conexiones;
};

void agregarNodo(Grafo &g) {
    g.nodos++;
    cout << "Nodo " << g.nodos - 1 << " agregado.\n";
}

void agregarConexion(Grafo &g) {
    int origen, destino;

    if (g.nodos < 2) {
        cout << "Necesitas al menos 2 nodos.\n";
        return;
    }

    cout << "Nodo de origen: ";
    cin >> origen;

    cout << "Nodo de destino: ";
    cin >> destino;

    if (origen < 0 || destino < 0 ||
        origen >= g.nodos || destino >= g.nodos) {
        cout << "Nodos invalidos.\n";
        return;
    }

    g.conexiones.push_back(make_pair(origen, destino));
    cout << "Conexion agregada.\n";
}

void mostrarGrafo(Grafo g) {
    cout << "\nNodos: " << g.nodos << endl;
    cout << "Conexiones:\n";

    if (g.conexiones.empty()) {
        cout << "No hay conexiones.\n";
    }

    for (int i = 0; i < g.conexiones.size(); i++) {
        cout << g.conexiones[i].first
             << " -> "
             << g.conexiones[i].second << endl;
    }
}

void guardar(Grafo g) {
    ofstream archivo("grafo.csv");

    if (!archivo) {
        cout << "Error al guardar.\n";
        return;
    }

    archivo << "nodos," << g.nodos << endl;
    archivo << "origen,destino" << endl;

    for (int i = 0; i < g.conexiones.size(); i++) {
        archivo << g.conexiones[i].first << ","
                << g.conexiones[i].second << endl;
    }

    archivo.close();
    cout << "Grafo guardado en grafo.csv\n";
}

void cargar(Grafo &g) {
    ifstream archivo("grafo.csv");

    if (!archivo) {
        cout << "No se encontro el archivo.\n";
        return;
    }

    string linea;
    int nodos;

    if (!getline(archivo, linea)) {
        cout << "Archivo vacio.\n";
        return;
    }

    // Leer la cantidad de nodos
    stringstream primeraLinea(linea);
    string etiqueta, cantidad;

    if (!getline(primeraLinea, etiqueta, ',') ||
        !getline(primeraLinea, cantidad) ||
        etiqueta != "nodos") {
        cout << "Formato CSV invalido.\n";
        return;
    }

    stringstream conversion(cantidad);

    if (!(conversion >> nodos) || nodos < 0) {
        cout << "Cantidad de nodos invalida.\n";
        return;
    }

    // Leer encabezado de conexiones
    if (!getline(archivo, linea) ||
        linea != "origen,destino") {
        cout << "Encabezado invalido.\n";
        return;
    }

    Grafo nuevo;
    nuevo.nodos = nodos;

    int origen, destino;

    // Leer cada conexion
    while (getline(archivo, linea)) {
        if (linea.empty())
            continue;

        stringstream fila(linea);
        string textoOrigen, textoDestino;

        if (!getline(fila, textoOrigen, ',') ||
            !getline(fila, textoDestino)) {
            cout << "Fila invalida.\n";
            return;
        }

        stringstream convOrigen(textoOrigen);
        stringstream convDestino(textoDestino);

        if (!(convOrigen >> origen) ||
            !(convDestino >> destino)) {
            cout << "Datos invalidos.\n";
            return;
        }

        if (origen < 0 || destino < 0 ||
            origen >= nodos || destino >= nodos) {
            cout << "Conexion invalida.\n";
            return;
        }

        nuevo.conexiones.push_back(
            make_pair(origen, destino)
        );
    }

    archivo.close();
    g = nuevo;

    cout << "Grafo cargado correctamente.\n";
}

int main() {
    Grafo g;
    g.nodos = 0;

    int opcion;

    do {
        cout << "\n--- GRAFO CSV ---\n";
        cout << "1. Agregar nodo\n";
        cout << "2. Agregar conexion\n";
        cout << "3. Mostrar grafo\n";
        cout << "4. Guardar CSV\n";
        cout << "5. Leer CSV\n";
        cout << "6. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            agregarNodo(g);
            break;

        case 2:
            agregarConexion(g);
            break;

        case 3:
            mostrarGrafo(g);
            break;

        case 4:
            guardar(g);
            break;

        case 5:
            cargar(g);
            break;

        case 6:
            cout << "Programa terminado.\n";
            break;

        default:
            cout << "Opcion invalida.\n";
        }

    } while (opcion != 6);

    return 0;
}