#pragma once
#include <iostream>
#include <string>
#include "Viaje.h"
using namespace std;

// ─────────────────────────────────────────
//  Nodo generico de la tabla hash
//  Almacena una clave (string) y un valor de tipo T
// ─────────────────────────────────────────
template <typename T>
struct NodoHash {
    string clave;
    T valor;
    NodoHash<T>* siguiente;

    NodoHash(const string& clave, const T& valor)
        : clave(clave), valor(valor), siguiente(nullptr) {
    }
};

// ─────────────────────────────────────────
//  Lista enlazada propia para el encadenamiento
//  (manejo de colisiones por separate chaining)
// ─────────────────────────────────────────
template <typename T>
struct ListaHash {
    NodoHash<T>* cabeza;

    ListaHash() : cabeza(nullptr) {}

    // Inserta al inicio o actualiza si la clave ya existe
    void insertar(const string& clave, const T& valor) {
        NodoHash<T>* actual = cabeza;
        while (actual) {
            if (actual->clave == clave) {
                actual->valor = valor;   // actualiza
                return;
            }
            actual = actual->siguiente;
        }
        // Si no existe -> inserta al inicio
        NodoHash<T>* nuevo = new NodoHash<T>(clave, valor);
        nuevo->siguiente = cabeza;
        cabeza = nuevo;
    }

    // Devuelve true y copia el valor por referencia si lo encuentra
    bool buscar(const string& clave, T& salida) {
        NodoHash<T>* actual = cabeza;
        while (actual) {
            if (actual->clave == clave) {
                salida = actual->valor;
                return true;
            }
            actual = actual->siguiente;
        }
        return false;
    }

    // Devuelve el puntero al nodo (o nullptr) para acceso directo
    NodoHash<T>* obtenerNodo(const string& clave) {
        NodoHash<T>* actual = cabeza;
        while (actual) {
            if (actual->clave == clave) return actual;
            actual = actual->siguiente;
        }
        return nullptr;
    }

    // Elimina un nodo por clave
    bool eliminar(const string& clave) {
        if (!cabeza) return false;

        if (cabeza->clave == clave) {
            NodoHash<T>* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
            return true;
        }

        NodoHash<T>* anterior = cabeza;
        while (anterior->siguiente) {
            if (anterior->siguiente->clave == clave) {
                NodoHash<T>* temp = anterior->siguiente;
                anterior->siguiente = temp->siguiente;
                delete temp;
                return true;
            }
            anterior = anterior->siguiente;
        }
        return false;
    }

    void limpiar() {
        while (cabeza) {
            NodoHash<T>* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }
};

// ─────────────────────────────────────────
//  Tabla Hash generica (templates)
//  Clave: string  |  Valor: tipo T (por ejemplo Viaje)
//  Resuelve colisiones con listas enlazadas propias
// ─────────────────────────────────────────
template <typename T>
class HashTable {
private:
    int tam;                 // numero de cubetas
    int cantidad;            // numero de elementos almacenados
    ListaHash<T>* tabla;     // arreglo dinamico de listas enlazadas

    // polynomial rolling hash, potencia de 31
    // "J" * 31^3 + "o" * 31^2 + "s" * 31^1 + "e" * 31^0
    int hash(const string& clave) const {
        unsigned long h = 0;
        for (char c : clave)
            h = h * 31 + c;
        return h % tam;
    }

public:
    HashTable(int tam = 101) : tam(tam), cantidad(0) {
        tabla = new ListaHash<T>[tam];
    }

    ~HashTable() {
        for (int i = 0; i < tam; i++)
            tabla[i].limpiar();
        delete[] tabla;
    }

    // Inserta o actualiza el valor asociado a la clave
    void insertar(const string& clave, const T& valor) {
        int idx = hash(clave);
        if (!tabla[idx].obtenerNodo(clave)) cantidad++;
        tabla[idx].insertar(clave, valor);
    }

    // Busca por clave; copia el valor en 'salida' y devuelve true si existe
    bool buscar(const string& clave, T& salida) {
        int idx = hash(clave);
        return tabla[idx].buscar(clave, salida);
    }

    // Acceso directo al nodo (nullptr si no existe)
    NodoHash<T>* obtener(const string& clave) {
        int idx = hash(clave);
        return tabla[idx].obtenerNodo(clave);
    }

    // Indica si la clave esta presente
    bool contiene(const string& clave) {
        return obtener(clave) != nullptr;
    }

    // Elimina el elemento asociado a la clave
    bool eliminar(const string& clave) {
        int idx = hash(clave);
        if (tabla[idx].eliminar(clave)) {
            cantidad--;
            return true;
        }
        return false;
    }

    int getCantidad() const { return cantidad; }
    bool estaVacia() const { return cantidad == 0; }
    double factorCarga() const { return (double)cantidad / tam; }

    // Recorre todos los elementos aplicando una funcion (clave, valor)
    template <typename Func>
    void recorrer(Func accion) {
        for (int i = 0; i < tam; i++) {
            NodoHash<T>* actual = tabla[i].cabeza;
            while (actual) {
                accion(actual->clave, actual->valor);
                actual = actual->siguiente;
            }
        }
    }

    void imprimir() {
        cout << "\n--- Tabla Hash (" << cantidad << " elementos) ---\n";
        for (int i = 0; i < tam; i++) {
            if (!tabla[i].cabeza) continue;
            cout << "tabla[" << i << "]: ";
            NodoHash<T>* actual = tabla[i].cabeza;
            while (actual) {
                cout << "[" << actual->clave << "] ";
                actual = actual->siguiente;
            }
            cout << "\n";
        }
        cout << "-----------------------------------\n";
    }
};

// ─────────────────────────────────────────
//  Especializacion de uso: tabla de viajes
//  Clave = idViaje  |  Valor = Viaje
// ─────────────────────────────────────────
class TablaViajes {
private:
    HashTable<Viaje> tabla;

public:
    TablaViajes(int tam = 101) : tabla(tam) {}

    void registrarViaje(const Viaje& v) {
        tabla.insertar(v.idViaje, v);
    }

    bool buscarViaje(const string& idViaje, Viaje& salida) {
        return tabla.buscar(idViaje, salida);
    }

    // Busca e imprime todos los viajes asociados a un pasajero por su nombre.
    // Devuelve la cantidad de coincidencias encontradas.
    int buscarPorPasajero(const string& nombrePasajero) {
        int encontrados = 0;
        tabla.recorrer([&](const string& clave, const Viaje& v) {
            if (v.pasajero == nombrePasajero) {
                v.imprimir();
                cout << "\n";
                encontrados++;
            }
            });
        return encontrados;
    }

    bool eliminarViaje(const string& idViaje) {
        return tabla.eliminar(idViaje);
    }

    bool actualizarEstado(const string& idViaje, EstadoViaje nuevo) {
        NodoHash<Viaje>* nodo = tabla.obtener(idViaje);
        if (!nodo) return false;
        nodo->valor.estado = nuevo;
        return true;
    }

    int totalViajes() const { return tabla.getCantidad(); }

    void imprimirTodos() {
        cout << "\n========= VIAJES REGISTRADOS =========\n";
        tabla.recorrer([](const string& clave, const Viaje& v) {
            v.imprimir();
            cout << "\n";
            });
        cout << "======================================\n";
    }
};