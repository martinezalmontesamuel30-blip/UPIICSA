#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// En archivos binarios usamos arreglos de char fijos para serializar directamente
struct AutoBin {
    char marca[20];
    int anio;
    double precio;
};

void escribirBinario(const string& ruta) {
    ofstream f(ruta, ios::binary);
    if (!f.is_open()) return;

    int cantidad = 3;
    AutoBin autos[3] = {
        {"Toyota", 2021, 350000.0},
        {"Honda", 2023, 410000.0},
        {"Kia", 2024, 385000.0}
    };

    f.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));
    f.write(reinterpret_cast<const char*>(autos), sizeof(autos));
    f.close();
    cout << "[BIN] Datos escritos en formato binario: " << ruta << "\n";
}

void leerBinarioAccesoAleatorio(const string& ruta, int indice) {
    ifstream f(ruta, ios::binary);
    if (!f.is_open()) return;

    int cantidad = 0;
    f.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
    cout << "\n--- Lectura Binaria (Total registros: " << cantidad << ") ---\n";

    AutoBin a;
    for (int i = 0; i < cantidad; ++i) {
        f.read(reinterpret_cast<char*>(&a), sizeof(AutoBin));
        cout << i << ": " << a.marca << " | Anio: " << a.anio << " | $" << a.precio << "\n";
    }

    // Acceso aleatorio directo al registro solicitado
    if (indice >= 0 && indice < cantidad) {
        streampos pos = sizeof(int) + static_cast<streampos>(indice) * sizeof(AutoBin);
        f.seekg(pos, ios::beg);
        f.read(reinterpret_cast<char*>(&a), sizeof(AutoBin));
        cout << "Acceso directo al indice " << indice << " -> " << a.marca
             << " (" << a.anio << ")\n";
    }
    f.close();
}

int main() {
    const string ruta = "datos_practica4.bin";
    escribirBinario(ruta);
    leerBinarioAccesoAleatorio(ruta, 1);
    return 0;
}
