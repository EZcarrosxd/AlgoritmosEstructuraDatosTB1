#pragma once
#include "Nodo.hpp"
#include <functional> 
#include <iostream>

template <typename T>
class ListaDoble {
private:
    Nodo<T>* inicio;
    Nodo<T>* fin;
    int cantidad;

public:
    ListaDoble() : inicio(nullptr), fin(nullptr), cantidad(0) {}[cite:61]

        ~ListaDoble() {
        while (inicio != nullptr) {
            eliminarInicio();
        }
    }

    void insertarFinal(T v) {
        Nodo<T>* nuevo = new Nodo<T>(v);
        if (cantidad == 0) {
            inicio = fin = nuevo;
        }
        else {
            fin->siguiente = nuevo;
            nuevo->anterior = fin;
            fin = nuevo;
        }
        cantidad++;
    }


    void eliminarInicio() {
        if (cantidad > 0) {
            Nodo<T>* temp = inicio;
            inicio = inicio->siguiente;
            if (inicio != nullptr) {
                inicio->anterior = nullptr;
            }
            else {
                fin = nullptr;
            }
            delete temp;
            cantidad--;
        }
    }


    T* buscar(std::function<bool(T)> criterio) {
        Nodo<T>* aux = inicio;
        while (aux != nullptr) {
            if (criterio(aux->elemento)) {
                return &(aux->elemento);
            }
            aux = aux->siguiente;
        }
        return nullptr;
    }


    void mostrarRecursivo(Nodo<T>* actual) {
        if (actual == nullptr) {
            std::cout << "nullptr" << std::endl;
            return;
        }
        std::cout << actual->elemento << " <-> ";
        mostrarRecursivo(actual->siguiente);
    }

    Nodo<T>* getInicio() { return inicio; }
    int getCantidad() { return cantidad; }
};