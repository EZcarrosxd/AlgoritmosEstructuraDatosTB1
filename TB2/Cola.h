#pragma once
#include <iostream>
#include <functional>

template <typename T>
class NodoCola {
public:
    T elemento;
    NodoCola<T>* siguiente;

    NodoCola(T v) : elemento(v), siguiente(nullptr) {}
};

template <typename T>
class Cola {
private:
    NodoCola<T>* frente;
    NodoCola<T>* final;
    int cantidad;

    // Función recursiva
    void imprimirRecursivoAux(NodoCola<T>* actual) {
        if (actual == nullptr) return;
        std::cout << " -> [Solicitud] ";
        imprimirRecursivoAux(actual->siguiente);
    }

public:
    Cola() : frente(nullptr), final(nullptr), cantidad(0) {}

    ~Cola() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    bool estaVacia() { return cantidad == 0; }

    void encolar(T v) {
        NodoCola<T>* nuevo = new NodoCola<T>(v);
        if (estaVacia()) {
            frente = final = nuevo;
        }
        else {
            final->siguiente = nuevo;
            final = nuevo;
        }
        cantidad++;
    }

    void desencolar() {
        if (!estaVacia()) {
            NodoCola<T>* temp = frente;
            frente = frente->siguiente;
            delete temp;
            cantidad--;
            if (frente == nullptr) final = nullptr;
        }
    }

    T obtenerFrente() {
        if (!estaVacia()) return frente->elemento;
        throw std::runtime_error("La fila está vacía");
    }


    void filtrarSolicitudes(std::function<bool(T)> condicion, std::function<void(T)> accion) {
        NodoCola<T>* aux = frente;
        while (aux != nullptr) {
            if (condicion(aux->elemento)) {
                accion(aux->elemento);
            }
            aux = aux->siguiente;
        }
    }

    void mostrarFila() {
        std::cout << "Estado de la fila de espera:" << std::endl;
        imprimirRecursivoAux(frente);
        std::cout << std::endl;
    }

    int getTamanio() { return cantidad; }
};