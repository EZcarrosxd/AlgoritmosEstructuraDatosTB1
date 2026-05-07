#pragma once
#include <string>
#include "Intersecion.h"

template <typename T>
class Conductor {
private:
    std::string nombre;
    Interseccion<T>* interseccion;

public:
    Conductor(std::string nombreConductor, Interseccion<T>* inter) {
        this->nombre = nombreConductor;
        this->interseccion = inter;
    }
    ~Conductor() {
    }
    std::string getNombre() { return this->nombre; }
    Interseccion<T>* getInterseccion() {
        return this->interseccion;
    }

    void actualizarPosicion(Interseccion<T>* nuevaInterseccion) {
        this->interseccion = nuevaInterseccion;
    }
};
