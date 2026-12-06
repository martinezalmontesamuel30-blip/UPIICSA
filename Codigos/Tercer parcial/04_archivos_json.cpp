#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <list>

using namespace std;

struct Persona {
    string nombre;
    int edad;
};

void escribirJSON(const string& ruta) {
    ofstream f(ruta);
    if (!f.is_open()) return;

    int entero = 7;
    double pi = 3.14159;
    string materia = "Programacion";
    int arreglo[3] = {10, 20, 30};
    Persona personas[2] = {{"Elena", 19}, {"Mateo", 24}};

    stack<int> pila; pila.push(5); pila.push(10); pila.push(15);
    queue<string> cola; cola.push("Inicio"); cola.push("Fin");
    list<int> lista = {9, 8, 7};

    f << "{\n";
    f << "  \"basicos\": { \"entero\": " << entero << ", \"decimal\": " << pi
      << ", \"texto\": \"" << materia << "\" },\n";

    f << "  \"arreglo\": [";
    for (int i = 0; i < 3; ++i) f << arreglo[i] << (i < 2 ? ", " : "");
    f << "],\n";

    f << "  \"personas\": [\n";
    for (int i = 0; i < 2; ++i) {
        f << "    { \"nombre\": \"" << personas[i].nombre << "\", \"edad\": " << personas[i].edad << " }"
          << (i < 1 ? "," : "") << "\n";
    }
    f << "  ],\n";

    vector<int> auxPila;
    while (!pila.empty()) { auxPila.push_back(pila.top()); pila.pop(); }
    f << "  \"pila\": [";
    for (size_t i = auxPila.size(); i > 0; --i)
        f << auxPila[i - 1] << (i > 1 ? ", " : "");
    f << "],\n";

    f << "  \"cola\": [";
    bool primero = true;
    while (!cola.empty()) {
        if (!primero) f << ", ";
        f << "\"" << cola.front() << "\"";
        cola.pop();
        primero = false;
    }
    f << "],\n";

    f << "  \"lista\": [";
    size_t idx = 0;
    for (int v : lista) {
        f << v << (++idx < lista.size() ? ", " : "");
    }
    f << "]\n";
    f << "}\n";

    f.close();
    cout << "[JSON] Archivo generado: " << ruta << "\n";
}

// Utilidad simple para leer arreglos numericos entre [ y ]
vector<int> extraerArregloInt(const string& linea) {
    vector<int> res;
    size_t ini = linea.find('[');
    size_t fin = linea.find(']');
    if (ini == string::npos || fin == string::npos) return res;
    string contenido = linea.substr(ini + 1, fin - ini - 1);
    stringstream ss(contenido);
    string token;
    while (getline(ss, token, ',')) {
        res.push_back(stoi(token));
    }
    return res;
}

void leerJSON(const string& ruta) {
    ifstream f(ruta);
    if (!f.is_open()) return;

    string linea;
    vector<int> arreglo;
    stack<int> pila;
    list<int> lista;

    cout << "\n--- Lectura desde JSON ---\n";
    while (getline(f, linea)) {
        if (linea.find("\"basicos\"") != string::npos) {
            cout << "Basicos -> " << linea << "\n";
        } else if (linea.find("\"arreglo\"") != string::npos) {
            arreglo = extraerArregloInt(linea);
            cout << "Arreglo -> ";
            for (int x : arreglo) cout << x << " ";
            cout << "\n";
        } else if (linea.find("\"nombre\"") != string::npos) {
            cout << "Persona -> " << linea << "\n";
        } else if (linea.find("\"pila\"") != string::npos) {
            for (int x : extraerArregloInt(linea)) pila.push(x);
            cout << "Pila (tope): " << pila.top() << "\n";
        } else if (linea.find("\"cola\"") != string::npos) {
            cout << "Cola -> " << linea << "\n";
        } else if (linea.find("\"lista\"") != string::npos) {
            for (int x : extraerArregloInt(linea)) lista.push_back(x);
            cout << "Lista -> ";
            for (int x : lista) cout << x << " ";
            cout << "\n";
        }
    }
    f.close();
}

int main() {
    const string ruta = "datos_practica3.json";
    escribirJSON(ruta);
    leerJSON(ruta);
    return 0;
}
