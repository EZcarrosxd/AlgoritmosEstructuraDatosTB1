#pragma once
#include <iostream>
#include <functional>
#include <vector>

template <typename T>
class NodoPila {
public:
    T elemento;
    NodoPila<T>* siguiente;

    NodoPila(T v) : elemento(v), siguiente(nullptr) {}
};

template <typename T>
class Pila {
private:
    NodoPila<T>* tope;
    int cantidad;

    void limpiarRecursivo(NodoPila<T>* actual) {
        if (actual == nullptr) return;
        limpiarRecursivo(actual->siguiente);
        delete actual;
    }

public:
    Pila() : tope(nullptr), cantidad(0) {}

    ~Pila() {
        limpiarRecursivo(tope);
    }

    bool estaVacia() { return cantidad == 0; }

    void apilar(T v) {
        NodoPila<T>* nuevo = new NodoPila<T>(v);
        nuevo->siguiente = tope;
        tope = nuevo;
        cantidad++;
    }

    void desapilar() {
        if (!estaVacia()) {
            NodoPila<T>* temp = tope;
            tope = tope->siguiente;
            delete temp;
            cantidad--;
        }
    }

    T obtenerTope() {
        if (!estaVacia()) return tope->elemento;
        throw std::runtime_error("La pila esta vacia.");
    }


    void recorrerHistorial(std::function<void(T)> accion) {
        NodoPila<T>* aux = tope;
        while (aux != nullptr) {
            accion(aux->elemento);
            aux = aux->siguiente;
        }
    }

    int getCantidad() { return cantidad; }

    vector<T> copiarAVector() {
        vector<T> resultado;
        NodoPila<T>* aux = tope;
        while (aux != nullptr) {
            resultado.push_back(aux->elemento);
            aux = aux->siguiente;
        }
        reverse(resultado.begin(), resultado.end());
        return resultado;
    }
};