#pragma once
#include <string>
#include "Intersecion.h"

template <typename T>
class Usuario {
protected:
    std::string nombre;
    Interseccion<T>* interseccion;
public:
    Usuario(std::string nombre, Interseccion<T>* inter) {
        this->nombre = nombre;
        this->interseccion = inter;
    }
    ~Usuario() {
    }
    std::string getNombre() {
        return this->nombre;
    }
    Interseccion<T>* getInterseccion() {
        return this->interseccion;
    }
    void actualizarPosicion(Interseccion<T>* nuevaInterseccion) {
        this->interseccion = nuevaInterseccion;
    }
};