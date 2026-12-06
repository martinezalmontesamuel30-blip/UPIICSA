#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <list>

using namespace std;

// Tipo de dato creado (retomando el Ejercicio 7: Persona)
struct Persona {
    string nombre;
    string apPaterno;
    string apMaterno;
    char genero;
    int edad;
};

// Dividir una linea CSV por comas
vector<string> splitCSV(const string& linea) {
    vector<string> campos;
    stringstream ss(linea);
    string item;
    while (getline(ss, item, ',')) {
        campos.push_back(item);
    }
    return campos;
}

void escribirCSV(const string& ruta) {
    ofstream archivo(ruta);
    if (!archivo.is_open()) {
        cerr << "Error al abrir " << ruta << " para escritura.\n";
        return;
    }

    // 1. Datos basicos
    int entero = 42;
    double decimal = 3.1416;
    string texto = "Hola_CSV";
    archivo << "TIPO,DATO\n";
    archivo << "BASICOS," << entero << "," << decimal << "," << texto << "\n";

    // 2. Arreglo estatico
    int arreglo[5] = {10, 20, 30, 40, 50};
    archivo << "ARREGLO";
    for (int i = 0; i < 5; ++i) archivo << "," << arreglo[i];
    archivo << "\n";

    // 3. Arreglo de tipo de dato creado (Persona)
    Persona personas[2] = {
        {"Ana", "Lopez", "Perez", 'F', 21},
        {"Luis", "Gomez", "Ruiz", 'M', 23}
    };
    for (int i = 0; i < 2; ++i) {
        archivo << "PERSONA," << personas[i].nombre << "," << personas[i].apPaterno
                << "," << personas[i].apMaterno << "," << personas[i].genero
                << "," << personas[i].edad << "\n";
    }

    // 4. ADT: Pila (stack)
    stack<int> pila;
    pila.push(100); pila.push(200); pila.push(300);
    archivo << "PILA";
    stack<int> auxPila = pila;
    vector<int> elementosPila;
    while (!auxPila.empty()) {
        elementosPila.push_back(auxPila.top());
        auxPila.pop();
    }
    for (auto it = elementosPila.rbegin(); it != elementosPila.rend(); ++it) {
        archivo << "," << *it;
    }
    archivo << "\n";

    // 5. ADT: Cola (queue)
    queue<string> cola;
    cola.push("Primero"); cola.push("Segundo"); cola.push("Tercero");
    archivo << "COLA";
    while (!cola.empty()) {
        archivo << "," << cola.front();
        cola.pop();
    }
    archivo << "\n";

    // 6. ADT: Lista (list)
    list<double> lista = {1.5, 2.5, 3.5};
    archivo << "LISTA";
    for (double v : lista) archivo << "," << v;
    archivo << "\n";

    archivo.close();
    cout << "[CSV] Datos escritos correctamente en " << ruta << "\n";
}

void leerCSV(const string& ruta) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        cerr << "Error al abrir " << ruta << " para lectura.\n";
        return;
    }

    string linea;
    getline(archivo, linea); // Saltar encabezado

    vector<int> arregloLeido;
    vector<Persona> personasLeidas;
    stack<int> pilaLeida;
    queue<string> colaLeida;
    list<double> listaLeida;

    cout << "\n--- Lectura desde CSV ---\n";
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        vector<string> cols = splitCSV(linea);
        if (cols[0] == "BASICOS") {
            cout << "Basicos -> int: " << stoi(cols[1])
                 << ", double: " << stod(cols[2])
                 << ", string: " << cols[3] << "\n";
        } else if (cols[0] == "ARREGLO") {
            for (size_t i = 1; i < cols.size(); ++i) arregloLeido.push_back(stoi(cols[i]));
            cout << "Arreglo -> ";
            for (int v : arregloLeido) cout << v << " ";
            cout << "\n";
        } else if (cols[0] == "PERSONA") {
            Persona p{cols[1], cols[2], cols[3], cols[4][0], stoi(cols[5])};
            personasLeidas.push_back(p);
        } else if (cols[0] == "PILA") {
            for (size_t i = 1; i < cols.size(); ++i) pilaLeida.push(stoi(cols[i]));
            cout << "Pila (tope): " << pilaLeida.top() << " (tamano: " << pilaLeida.size() << ")\n";
        } else if (cols[0] == "COLA") {
            for (size_t i = 1; i < cols.size(); ++i) colaLeida.push(cols[i]);
            cout << "Cola (frente): " << colaLeida.front() << " (tamano: " << colaLeida.size() << ")\n";
        } else if (cols[0] == "LISTA") {
            for (size_t i = 1; i < cols.size(); ++i) listaLeida.push_back(stod(cols[i]));
            cout << "Lista -> ";
            for (double d : listaLeida) cout << d << " ";
            cout << "\n";
        }
    }

    cout << "Personas leidas (" << personasLeidas.size() << "):\n";
    for (const auto& p : personasLeidas) {
        cout << "  - " << p.nombre << " " << p.apPaterno << " " << p.apMaterno
             << " | Genero: " << p.genero << " | Edad: " << p.edad << "\n";
    }
    archivo.close();
}

int main() {
    const string archivoCSV = "datos_practica11.csv";
    escribirCSV(archivoCSV);
    leerCSV(archivoCSV);
    return 0;
}
