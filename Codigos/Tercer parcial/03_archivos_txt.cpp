#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <list>

using namespace std;

// Tipo de dato creado: Auto (Ejercicio 7)
struct Auto {
    string marca;
    int anio;
    double precio;
};

void escribirTXT(const string& ruta) {
    ofstream f(ruta);
    if (!f.is_open()) return;

    // 1. Datos basicos
    int edad = 25;
    float promedio = 9.4f;
    string nombre = "Mariana";

    f << "[BASICOS]\n";
    f << edad << " " << promedio << " " << nombre << "\n";

    // 2. Arreglo
    int numeros[5] = {2, 4, 6, 8, 10};
    f << "[ARREGLO]\n";
    f << 5 << "\n";
    for (int i = 0; i < 5; ++i) f << numeros[i] << " ";
    f << "\n";

    // 3. Arreglo de tipo creado
    Auto autos[2] = {{"Nissan", 2022, 310000.0}, {"Mazda", 2024, 420000.5}};
    f << "[AUTOS]\n";
    f << 2 << "\n";
    for (int i = 0; i < 2; ++i) {
        f << autos[i].marca << " " << autos[i].anio << " " << autos[i].precio << "\n";
    }

    // 4. ADTs
    stack<int> pila; pila.push(11); pila.push(22); pila.push(33);
    queue<string> cola; cola.push("Turno1"); cola.push("Turno2");
    list<int> lista = {7, 14, 21};

    f << "[PILA]\n";
    vector<int> aux;
    while (!pila.empty()) { aux.push_back(pila.top()); pila.pop(); }
    f << aux.size() << "\n";
    for (auto it = aux.rbegin(); it != aux.rend(); ++it) f << *it << " ";
    f << "\n";

    f << "[COLA]\n";
    f << cola.size() << "\n";
    while (!cola.empty()) { f << cola.front() << " "; cola.pop(); }
    f << "\n";

    f << "[LISTA]\n";
    f << lista.size() << "\n";
    for (int v : lista) f << v << " ";
    f << "\n";

    f.close();
    cout << "[TXT] Archivo generado: " << ruta << "\n";
}

void leerTXT(const string& ruta) {
    ifstream f(ruta);
    if (!f.is_open()) return;

    string seccion;
    int edad; float promedio; string nombre;
    vector<int> arreglo;
    vector<Auto> autos;
    stack<int> pila;
    queue<string> cola;
    list<int> lista;

    while (f >> seccion) {
        if (seccion == "[BASICOS]") {
            f >> edad >> promedio >> nombre;
        } else if (seccion == "[ARREGLO]") {
            int n, val; f >> n;
            for (int i = 0; i < n; ++i) { f >> val; arreglo.push_back(val); }
        } else if (seccion == "[AUTOS]") {
            int n; f >> n;
            for (int i = 0; i < n; ++i) {
                Auto a; f >> a.marca >> a.anio >> a.precio;
                autos.push_back(a);
            }
        } else if (seccion == "[PILA]") {
            int n, val; f >> n;
            for (int i = 0; i < n; ++i) { f >> val; pila.push(val); }
        } else if (seccion == "[COLA]") {
            int n; string val; f >> n;
            for (int i = 0; i < n; ++i) { f >> val; cola.push(val); }
        } else if (seccion == "[LISTA]") {
            int n, val; f >> n;
            for (int i = 0; i < n; ++i) { f >> val; lista.push_back(val); }
        }
    }
    f.close();

    cout << "\n--- Lectura desde TXT ---\n";
    cout << "Basicos -> " << edad << ", " << promedio << ", " << nombre << "\n";
    cout << "Arreglo -> ";
    for (int x : arreglo) cout << x << " ";
    cout << "\nAutos:\n";
    for (const auto& a : autos)
        cout << "  - " << a.marca << " (" << a.anio << ") $" << a.precio << "\n";
    cout << "Pila (tope): " << pila.top() << "\n";
    cout << "Cola (frente): " << cola.front() << "\n";
    cout << "Lista -> ";
    for (int x : lista) cout << x << " ";
    cout << "\n";
}

int main() {
    const string ruta = "datos_practica2.txt";
    escribirTXT(ruta);
    leerTXT(ruta);
    return 0;
}
