#pragma once
#include <iostream>
#include <algorithm>
using namespace std;

template <typename T>
class NodoAVL {
public:
    T valor;
    NodoAVL<T>* derecha;
    NodoAVL<T>* izquierda;
    int altura; // Guardamos la altura de cada nodo para calcular el factor de balanceo sin recalcular todo el árbol.

    NodoAVL(T v) : valor(v), derecha(nullptr), izquierda(nullptr), altura(1) {};
};

template <typename T>
class ArbolAVL {
private:
    NodoAVL<T>* raiz;

    // Retorna la altura de un nodo de manera segura contra punteros nulos.
    int getAltura(NodoAVL<T>* nodo) {
        return (nodo == nullptr) ? 0 : nodo->altura;
    }

    // Calcula el factor de equilibrio (balance). 
    // Si da > 1 o < -1, significa que el subárbol está desbalanceado.
    int getFactorBalanceo(NodoAVL<T>* nodo) {
        return (nodo == nullptr) ? 0 : getAltura(nodo->izquierda) - getAltura(nodo->derecha);
    }

    // Rotación simple a la derecha para solucionar desbalance Izquierda-Izquierda.
    NodoAVL<T>* rotarDerecha(NodoAVL<T>* y) {
        NodoAVL<T>* x = y->izquierda;
        NodoAVL<T>* T2 = x->derecha;

        // Se reasignan los punteros de rotación
        x->derecha = y;
        y->izquierda = T2;

        // Se actualizan las alturas recalculando con el subnodo más alto
        y->altura = max(getAltura(y->izquierda), getAltura(y->derecha)) + 1;
        x->altura = max(getAltura(x->izquierda), getAltura(x->derecha)) + 1;

        return x; // Nueva raíz del subárbol
    }

    // Rotación simple a la izquierda para solucionar desbalance Derecha-Derecha.
    NodoAVL<T>* rotarIzquierda(NodoAVL<T>* x) {
        NodoAVL<T>* y = x->derecha;
        NodoAVL<T>* T2 = y->izquierda;

        y->izquierda = x;
        x->derecha = T2;

        x->altura = max(getAltura(x->izquierda), getAltura(x->derecha)) + 1;
        y->altura = max(getAltura(y->izquierda), getAltura(y->derecha)) + 1;

        return y;
    }

    // Inserción recursiva AVL. Asegura el balance al retornar y reestructurar desde las hojas hacia la raíz.
    NodoAVL<T>* insertar(NodoAVL<T>* nodo, T valor) {
        if (nodo == nullptr) {
            return new NodoAVL<T>(valor);
        }

        if (valor < nodo->valor)
            nodo->izquierda = insertar(nodo->izquierda, valor);
        else if (valor > nodo->valor)
            nodo->derecha = insertar(nodo->derecha, valor);
        else
            return nodo; // No duplicados

        // 1. Actualizar la altura del nodo actual posterior a la inserción
        nodo->altura = 1 + max(getAltura(nodo->izquierda), getAltura(nodo->derecha));

        // 2. Obtener el factor de balanceo para verificar la estabilidad
        int balance = getFactorBalanceo(nodo);

        // Si el nodo se desbalancea, evaluamos 4 casos posibles usando rotaciones:

        // Caso Izquierda - Izquierda
        if (balance > 1 && valor < nodo->izquierda->valor)
            return rotarDerecha(nodo);

        // Caso Derecha - Derecha
        if (balance < -1 && valor > nodo->derecha->valor)
            return rotarIzquierda(nodo);

        // Caso Izquierda - Derecha (Rotación doble)
        if (balance > 1 && valor > nodo->izquierda->valor) {
            nodo->izquierda = rotarIzquierda(nodo->izquierda);
            return rotarDerecha(nodo);
        }

        // Caso Derecha - Izquierda (Rotación doble)
        if (balance < -1 && valor < nodo->derecha->valor) {
            nodo->derecha = rotarDerecha(nodo->derecha);
            return rotarIzquierda(nodo);
        }

        return nodo; // Retorna el puntero del nodo sin cambios si se mantiene balanceado
    }

    void inOrden(NodoAVL<T>* raiz) {
        if (raiz == nullptr) return;
        inOrden(raiz->izquierda);
        cout << raiz->valor << " ";
        inOrden(raiz->derecha);
    }

    void DestruirArbol(NodoAVL<T>* raiz) {
        if (raiz == nullptr) return;
        DestruirArbol(raiz->izquierda);
        DestruirArbol(raiz->derecha);
        delete raiz;
    }

public:
    ArbolAVL() : raiz(nullptr) {};
    ~ArbolAVL() { DestruirArbol(this->raiz); }

    void insertarValor(T valor) {
        this->raiz = insertar(this->raiz, valor);
    }

    void imprimirInOrden(void) {
        inOrden(this->raiz);
        cout << "\n";
    }

    T getMaximo(void) {
        NodoAVL<T>* actual = this->raiz;
        while (actual && actual->derecha) actual = actual->derecha;
        return actual->valor;
    }

    T getMinimo(void) {
        NodoAVL<T>* actual = this->raiz;
        while (actual && actual->izquierda) actual = actual->izquierda;
        return actual->valor;
    }
};