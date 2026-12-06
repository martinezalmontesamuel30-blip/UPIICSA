#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib>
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
    ofstream archivo("grafo.xml");

    if (!archivo) {
        cout << "Error al guardar.\n";
        return;
    }

    archivo << "<?xml version=\"1.0\"?>\n";
    archivo << "<grafo>\n";
    archivo << "  <nodos>" << g.nodos << "</nodos>\n";
    archivo << "  <conexiones>\n";

    for (int i = 0; i < g.conexiones.size(); i++) {
        archivo << "    <conexion>\n";
        archivo << "      <origen>"
                << g.conexiones[i].first
                << "</origen>\n";
        archivo << "      <destino>"
                << g.conexiones[i].second
                << "</destino>\n";
        archivo << "    </conexion>\n";
    }

    archivo << "  </conexiones>\n";
    archivo << "</grafo>\n";

    archivo.close();
    cout << "Grafo guardado en grafo.xml\n";
}

// Extrae el contenido de una etiqueta XML sencilla
string extraer(string texto, string etiqueta) {
    string inicio = "<" + etiqueta + ">";
    string fin = "</" + etiqueta + ">";

    size_t a = texto.find(inicio);

    if (a == string::npos)
        return "";

    a += inicio.length();

    size_t b = texto.find(fin, a);

    if (b == string::npos)
        return "";

    return texto.substr(a, b - a);
}

void cargar(Grafo &g) {
    ifstream archivo("grafo.xml");

    if (!archivo) {
        cout << "No se encontro el archivo.\n";
        return;
    }

    string contenido, linea;

    while (getline(archivo, linea)) {
        contenido += linea + "\n";
    }

    archivo.close();

    string textoNodos = extraer(contenido, "nodos");

    if (textoNodos.empty()) {
        cout << "Archivo XML invalido.\n";
        return;
    }

    int nodos = atoi(textoNodos.c_str());

    if (nodos < 0) {
        cout << "Cantidad de nodos invalida.\n";
        return;
    }

    Grafo nuevo;
    nuevo.nodos = nodos;

    size_t posicion = 0;

    while (true) {
        size_t inicio = contenido.find("<conexion>", posicion);

        if (inicio == string::npos)
            break;

        size_t fin = contenido.find("</conexion>", inicio);

        if (fin == string::npos) {
            cout << "Conexion incompleta.\n";
            return;
        }

        string bloque = contenido.substr(
            inicio, fin - inicio
        );

        string textoOrigen = extraer(bloque, "origen");
        string textoDestino = extraer(bloque, "destino");

        if (textoOrigen.empty() || textoDestino.empty()) {
            cout << "Conexion invalida.\n";
            return;
        }

        int origen = atoi(textoOrigen.c_str());
        int destino = atoi(textoDestino.c_str());

        if (origen < 0 || destino < 0 ||
            origen >= nodos || destino >= nodos) {
            cout << "Nodos invalidos en el archivo.\n";
            return;
        }

        nuevo.conexiones.push_back(
            make_pair(origen, destino)
        );

        posicion = fin + 11;
    }

    g = nuevo;
    cout << "Grafo cargado correctamente.\n";
}

int main() {
    Grafo g;
    g.nodos = 0;

    int opcion;

    do {
        cout << "\n--- GRAFO XML ---\n";
        cout << "1. Agregar nodo\n";
        cout << "2. Agregar conexion\n";
        cout << "3. Mostrar grafo\n";
        cout << "4. Guardar XML\n";
        cout << "5. Leer XML\n";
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