#pragma once
#include <iostream>
using namespace std;

enum Color { ROJO, NEGRO };

template <typename T>
class NodoRojoNegro {
public:
    T valor;
    NodoRojoNegro<T>* derecha;
    NodoRojoNegro<T>* izquierda;
    NodoRojoNegro<T>* padre;
    Color color;

    NodoRojoNegro(T v) : valor(v), derecha(nullptr), izquierda(nullptr), padre(nullptr), color(ROJO) {};
};

template <typename T>
class ArbolRojoNegro {
private:
    NodoRojoNegro<T>* raiz;

    void rotarIzquierda(NodoRojoNegro<T>*& r, NodoRojoNegro<T>* x) {
        NodoRojoNegro<T>* y = x->derecha;
        x->derecha = y->izquierda;
        if (y->izquierda != nullptr) y->izquierda->padre = x;
        y->padre = x->padre;
        if (x->padre == nullptr) r = y;
        else if (x == x->padre->izquierda) x->padre->izquierda = y;
        else x->padre->derecha = y;
        y->izquierda = x;
        x->padre = y;
    }

    void rotarDerecha(NodoRojoNegro<T>*& r, NodoRojoNegro<T>* y) {
        NodoRojoNegro<T>* x = y->izquierda;
        y->izquierda = x->derecha;
        if (x->derecha != nullptr) x->derecha->padre = y;
        x->padre = y->padre;
        if (y->padre == nullptr) r = x;
        else if (y == y->padre->izquierda) y->padre->izquierda = x;
        else y->padre->derecha = x;
        x->derecha = y;
        y->padre = x;
    }

    void corregirBalanceo(NodoRojoNegro<T>*& r, NodoRojoNegro<T>* z) {
        while (z != r && z->padre->color == ROJO) {
            if (z->padre == z->padre->padre->izquierda) {
                NodoRojoNegro<T>* tio = z->padre->padre->derecha;
                if (tio != nullptr && tio->color == ROJO) {
                    z->padre->color = NEGRO;
                    tio->color = NEGRO;
                    z->padre->padre->color = ROJO;
                    z = z->padre->padre;
                }
                else {
                    if (z == z->padre->derecha) {
                        z = z->padre;
                        rotarIzquierda(r, z);
                    }
                    z->padre->color = NEGRO;
                    z->padre->padre->color = ROJO;
                    rotarDerecha(r, z->padre->padre);
                }
            }
            else {
                NodoRojoNegro<T>* tio = z->padre->padre->izquierda;
                if (tio != nullptr && tio->color == ROJO) {
                    z->padre->color = NEGRO;
                    tio->color = NEGRO;
                    z->padre->padre->color = ROJO;
                    z = z->padre->padre;
                }
                else {
                    if (z == z->padre->izquierda) {
                        z = z->padre;
                        rotarDerecha(r, z);
                    }
                    z->padre->color = NEGRO;
                    z->padre->padre->color = ROJO;
                    rotarIzquierda(r, z->padre->padre);
                }
            }
        }
        r->color = NEGRO;
    }

    void inOrden(NodoRojoNegro<T>* nodo) {
        if (nodo == nullptr) return;
        inOrden(nodo->izquierda);
        cout << nodo->valor << " ";
        inOrden(nodo->derecha);
    }

    void DestruirArbol(NodoRojoNegro<T>* nodo) {
        if (nodo == nullptr) return;
        DestruirArbol(nodo->izquierda);
        DestruirArbol(nodo->derecha);
        delete nodo;
    }

public:
    ArbolRojoNegro() : raiz(nullptr) {}
    ~ArbolRojoNegro() { DestruirArbol(this->raiz); }

    void insertarValor(T valor) {
        NodoRojoNegro<T>* z = new NodoRojoNegro<T>(valor);
        NodoRojoNegro<T>* y = nullptr;
        NodoRojoNegro<T>* x = this->raiz;

        while (x != nullptr) {
            y = x;
            if (z->valor < x->valor) x = x->izquierda;
            else if (z->valor > x->valor) x = x->derecha;
            else { delete z; return; }
        }
        z->padre = y;
        if (y == nullptr) raiz = z;
        else if (z->valor < y->valor) y->izquierda = z;
        else y->derecha = z;

        corregirBalanceo(this->raiz, z);
    }

    void imprimirInOrden() { inOrden(this->raiz); }
};