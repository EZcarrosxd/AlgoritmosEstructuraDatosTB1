#pragma once
#include <iostream>
#include <functional>

template <typename T>
class Nodo {
public:
    T elemento;
    Nodo<T>* siguiente;
    Nodo<T>* anterior;
    Nodo(T v) : elemento(v), siguiente(nullptr), anterior(nullptr) {}
};

template <typename T>
class ListaDoble {
private:
    Nodo<T>* inicio;
    Nodo<T>* fin;
    int cantidad;

public:
    ListaDoble() : inicio(nullptr), fin(nullptr), cantidad(0) {}

    ~ListaDoble() {
        while (this->inicio != nullptr) {
            eliminarInicio();
        }
    }

    bool estaVacio(void) { return this->cantidad == 0; }

    void insertarFinal(T v) {
        Nodo<T>* nuevo = new Nodo<T>(v);
        if (this->estaVacio()) {
            this->inicio = this->fin = nuevo;
        }
        else {
            this->fin->siguiente = nuevo;
            nuevo->anterior = this->fin;
            this->fin = nuevo;
        }
        this->cantidad++;
    }


    void eliminarInicio() {
        if (!this->estaVacio()) {
            Nodo<T>* temp = this->inicio;
            this->inicio = this->inicio->siguiente;
            if (this->inicio != nullptr) {
                this->inicio->anterior = nullptr;
            }
            else {
                this->fin = nullptr;
            }
            delete temp;
            this->cantidad--;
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

    void eliminarFinal() {
        if (!this->estaVacio()) {
            Nodo<T>* temp = this->fin;
            this->fin = this->fin->anterior;
            if (this->fin != nullptr) {
                this->fin->siguiente = nullptr;
            }
            else {
                this->inicio = nullptr;
            }
            delete temp;
            this->cantidad--;
        }
    }

    Nodo<T>* getInicio() { return inicio; }
    int getCantidad() { return cantidad; }
};