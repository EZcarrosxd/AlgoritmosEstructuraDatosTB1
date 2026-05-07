#pragma once

template <typename T>
class Nodo {
public:
    T elemento;
    Nodo<T>* siguiente;
    Nodo<T>* anterior;

    Nodo(T v) : elemento(v), siguiente(nullptr), anterior(nullptr) {}
};
