#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <list>

using namespace std;

struct Persona {
    string nombre;
    string apPaterno;
    int edad;
};

// Extraer contenido entre <tag> y </tag> dentro de una linea
string extraerValorTag(const string& linea, const string& tag) {
    string abrir = "<" + tag + ">";
    string cerrar = "</" + tag + ">";
    size_t ini = linea.find(abrir);
    size_t fin = linea.find(cerrar);
    if (ini == string::npos || fin == string::npos) return "";
    ini += abrir.size();
    return linea.substr(ini, fin - ini);
}

void escribirXML(const string& ruta) {
    ofstream f(ruta);
    if (!f.is_open()) return;

    int entero = 15;
    double precio = 199.99;
    string curso = "Estructura_de_Datos";

    int arreglo[4] = {5, 10, 15, 20};
    Persona grupo[2] = {{"Carlos", "Mendez", 20}, {"Sofia", "Torres", 22}};

    stack<int> pila; pila.push(1); pila.push(2); pila.push(3);
    queue<string> cola; cola.push("A"); cola.push("B"); cola.push("C");
    list<int> lista = {100, 200, 300};

    f << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    f << "<Datos>\n";
    f << "  <Basicos>\n";
    f << "    <Entero>" << entero << "</Entero>\n";
    f << "    <Decimal>" << precio << "</Decimal>\n";
    f << "    <Cadena>" << curso << "</Cadena>\n";
    f << "  </Basicos>\n";

    f << "  <Arreglo>\n";
    for (int i = 0; i < 4; ++i) f << "    <Item>" << arreglo[i] << "</Item>\n";
    f << "  </Arreglo>\n";

    f << "  <Personas>\n";
    for (int i = 0; i < 2; ++i) {
        f << "    <Persona>\n";
        f << "      <Nombre>" << grupo[i].nombre << "</Nombre>\n";
        f << "      <Apellido>" << grupo[i].apPaterno << "</Apellido>\n";
        f << "      <Edad>" << grupo[i].edad << "</Edad>\n";
        f << "    </Persona>\n";
    }
    f << "  </Personas>\n";

    f << "  <Pila>\n";
    vector<int> tmp;
    while (!pila.empty()) { tmp.push_back(pila.top()); pila.pop(); }
    for (auto it = tmp.rbegin(); it != tmp.rend(); ++it)
        f << "    <ElemPila>" << *it << "</ElemPila>\n";
    f << "  </Pila>\n";

    f << "  <Cola>\n";
    while (!cola.empty()) {
        f << "    <ElemCola>" << cola.front() << "</ElemCola>\n";
        cola.pop();
    }
    f << "  </Cola>\n";

    f << "  <Lista>\n";
    for (int v : lista) f << "    <ElemLista>" << v << "</ElemLista>\n";
    f << "  </Lista>\n";
    f << "</Datos>\n";

    f.close();
    cout << "[XML] Archivo generado: " << ruta << "\n";
}

void leerXML(const string& ruta) {
    ifstream f(ruta);
    if (!f.is_open()) return;

    string linea;
    int entero = 0;
    double decimal = 0.0;
    string cadena;
    vector<int> arreglo;
    vector<Persona> personas;
    stack<int> pila;
    queue<string> cola;
    list<int> lista;

    Persona actual{};
    while (getline(f, linea)) {
        if (linea.find("<Entero>") != string::npos) entero = stoi(extraerValorTag(linea, "Entero"));
        else if (linea.find("<Decimal>") != string::npos) decimal = stod(extraerValorTag(linea, "Decimal"));
        else if (linea.find("<Cadena>") != string::npos) cadena = extraerValorTag(linea, "Cadena");
        else if (linea.find("<Item>") != string::npos) arreglo.push_back(stoi(extraerValorTag(linea, "Item")));
        else if (linea.find("<Nombre>") != string::npos) actual.nombre = extraerValorTag(linea, "Nombre");
        else if (linea.find("<Apellido>") != string::npos) actual.apPaterno = extraerValorTag(linea, "Apellido");
        else if (linea.find("<Edad>") != string::npos) actual.edad = stoi(extraerValorTag(linea, "Edad"));
        else if (linea.find("</Persona>") != string::npos) personas.push_back(actual);
        else if (linea.find("<ElemPila>") != string::npos) pila.push(stoi(extraerValorTag(linea, "ElemPila")));
        else if (linea.find("<ElemCola>") != string::npos) cola.push(extraerValorTag(linea, "ElemCola"));
        else if (linea.find("<ElemLista>") != string::npos) lista.push_back(stoi(extraerValorTag(linea, "ElemLista")));
    }
    f.close();

    cout << "\n--- Lectura desde XML ---\n";
    cout << "Basicos -> " << entero << ", " << decimal << ", " << cadena << "\n";
    cout << "Arreglo -> ";
    for (int x : arreglo) cout << x << " ";
    cout << "\nPersonas:\n";
    for (const auto& p : personas)
        cout << "  - " << p.nombre << " " << p.apPaterno << " (" << p.edad << " anios)\n";
    cout << "Pila (tope): " << pila.top() << "\n";
    cout << "Cola (frente): " << cola.front() << "\n";
    cout << "Lista -> ";
    for (int x : lista) cout << x << " ";
    cout << "\n";
}

int main() {
    const string ruta = "datos_practica1.xml";
    escribirXML(ruta);
    leerXML(ruta);
    return 0;
}
