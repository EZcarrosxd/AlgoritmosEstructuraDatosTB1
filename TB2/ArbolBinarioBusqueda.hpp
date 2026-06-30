#pragma once
#include <iostream>
using namespace std;

template <typename T>
class NodoArbol {
public:
    T valor;
    NodoArbol<T>* derecha;
    NodoArbol<T>* izquierda;

    NodoArbol(T v) : valor(v), derecha(nullptr), izquierda(nullptr) {};
};

template <typename T>
class ArbolBinario {
private:
    NodoArbol<T>* raiz;
    void insertar(NodoArbol<T>*& raiz, T valor) {
        if (raiz == nullptr) {
            raiz = new NodoArbol<T>(valor);
            return;
        }
        if (valor < raiz->valor) return insertar(raiz->izquierda, valor);
        else if (valor > raiz->valor) return insertar(raiz->derecha, valor);
        // No se insertan repetidos
    }
    void inOrden(NodoArbol<T>* raiz) {
        if (raiz == nullptr) return;
        inOrden(raiz->izquierda);
        cout << raiz->valor << " ";
        inOrden(raiz->derecha);
    }
    bool buscar(NodoArbol<T>* raiz, T valor) {
        if (raiz == nullptr) return false;
        if (raiz->valor == valor) return true;
        if (valor < raiz->valor) return buscar(raiz->izquierda, valor);
        else return buscar(raiz->derecha, valor);
    }
    void ImprimirSubarbol(NodoArbol<T>* nodo, const std::string& prefijo, bool esDerecha) {
        if (nodo == nullptr) return;
        ImprimirSubarbol(nodo->derecha, prefijo + (esDerecha ? "    " : "|   "), true);
        cout << prefijo << "|-- " << nodo->valor << "\n";
        ImprimirSubarbol(nodo->izquierda, prefijo + (esDerecha ? "|   " : "    "), false);
    }
    void DestruirArbol(NodoArbol<T>* raiz) {
        if (raiz == nullptr)
            return;
        DestruirArbol(raiz->izquierda);
        DestruirArbol(raiz->derecha);
        delete raiz;
    }
public:
    ArbolBinario() : raiz(nullptr) {};
    ~ArbolBinario() {
        DestruirArbol(this->raiz);
    }
    void insertarValor(T valor) {
        insertar(this->raiz, valor);
    }
    void imprimirInOrden(void) {
        inOrden(this->raiz);
    }
    void buscarValor(T valor) {
        if (buscar(this->raiz, valor)) cout << valor << " pertenece al arbol\n";
        else cout << valor << " no pertenece al arbol\n";
    }
    T getMaximo(void) {
        NodoArbol<T>* actual = this->raiz;
        while (actual->derecha) actual = actual->derecha;
        return actual->valor;
    }
    T getMinimo(void) {
        NodoArbol<T>* actual = this->raiz;
        while (actual->izquierda) actual = actual->izquierda;
        return actual->valor;
    }
    void imprimirArbol(void) {
        if (!this->raiz) cout << "Arbol vacio\n";
        else {
            ImprimirSubarbol(this->raiz->derecha, "", true);
            cout << this->raiz->valor << "\n";
            ImprimirSubarbol(this->raiz->izquierda, "", false);
        }
    }
};