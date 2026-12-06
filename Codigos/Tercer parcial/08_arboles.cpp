#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

struct Nodo {
    int dato;
    Nodo* izq;
    Nodo* der;
    Nodo(int v) : dato(v), izq(nullptr), der(nullptr) {}
};

class ArbolBinarioBusqueda {
private:
    Nodo* raiz;

    Nodo* insertarRec(Nodo* nodo, int valor) {
        if (!nodo) return new Nodo(valor);
        if (valor < nodo->dato) nodo->izq = insertarRec(nodo->izq, valor);
        else if (valor > nodo->dato) nodo->der = insertarRec(nodo->der, valor);
        return nodo;
    }

    bool buscarRec(Nodo* nodo, int valor) const {
        if (!nodo) return false;
        if (nodo->dato == valor) return true;
        return valor < nodo->dato ? buscarRec(nodo->izq, valor) : buscarRec(nodo->der, valor);
    }

    Nodo* minimo(Nodo* nodo) const {
        while (nodo && nodo->izq) nodo = nodo->izq;
        return nodo;
    }

    Nodo* eliminarRec(Nodo* nodo, int valor) {
        if (!nodo) return nullptr;
        if (valor < nodo->dato) nodo->izq = eliminarRec(nodo->izq, valor);
        else if (valor > nodo->dato) nodo->der = eliminarRec(nodo->der, valor);
        else {
            if (!nodo->izq) {
                Nodo* temp = nodo->der;
                delete nodo;
                return temp;
            } else if (!nodo->der) {
                Nodo* temp = nodo->izq;
                delete nodo;
                return temp;
            }
            Nodo* sucesor = minimo(nodo->der);
            nodo->dato = sucesor->dato;
            nodo->der = eliminarRec(nodo->der, sucesor->dato);
        }
        return nodo;
    }

    void inordenRec(Nodo* nodo) const {
        if (!nodo) return;
        inordenRec(nodo->izq);
        cout << nodo->dato << " ";
        inordenRec(nodo->der);
    }

    void preordenRec(Nodo* nodo) const {
        if (!nodo) return;
        cout << nodo->dato << " ";
        preordenRec(nodo->izq);
        preordenRec(nodo->der);
    }

    void postordenRec(Nodo* nodo) const {
        if (!nodo) return;
        postordenRec(nodo->izq);
        postordenRec(nodo->der);
        cout << nodo->dato << " ";
    }

    int alturaRec(Nodo* nodo) const {
        if (!nodo) return 0;
        return 1 + max(alturaRec(nodo->izq), alturaRec(nodo->der));
    }

    void liberarRec(Nodo* nodo) {
        if (!nodo) return;
        liberarRec(nodo->izq);
        liberarRec(nodo->der);
        delete nodo;
    }

public:
    ArbolBinarioBusqueda() : raiz(nullptr) {}
    ~ArbolBinarioBusqueda() { liberarRec(raiz); }

    void insertar(int valor) { raiz = insertarRec(raiz, valor); }
    bool buscar(int valor) const { return buscarRec(raiz, valor); }
    void eliminar(int valor) { raiz = eliminarRec(raiz, valor); }
    int altura() const { return alturaRec(raiz); }

    void inorden() const { cout << "Inorden:   "; inordenRec(raiz); cout << "\n"; }
    void preorden() const { cout << "Preorden:  "; preordenRec(raiz); cout << "\n"; }
    void postorden() const { cout << "Postorden: "; postordenRec(raiz); cout << "\n"; }

    void porNiveles() const {
        if (!raiz) return;
        queue<Nodo*> q;
        q.push(raiz);
        cout << "Niveles:   ";
        while (!q.empty()) {
            Nodo* actual = q.front();
            q.pop();
            cout << actual->dato << " ";
            if (actual->izq) q.push(actual->izq);
            if (actual->der) q.push(actual->der);
        }
        cout << "\n";
    }
};

int main() {
    ArbolBinarioBusqueda abb;
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : valores) abb.insertar(v);

    cout << "--- Arbol Binario de Busqueda ---\n";
    abb.inorden();
    abb.preorden();
    abb.postorden();
    abb.porNiveles();
    cout << "Altura del arbol: " << abb.altura() << "\n";

    cout << "Buscar 40: " << (abb.buscar(40) ? "Encontrado" : "No encontrado") << "\n";
    cout << "Eliminando 30...\n";
    abb.eliminar(30);
    abb.inorden();
    return 0;
}
