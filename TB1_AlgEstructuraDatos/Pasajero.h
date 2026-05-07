#pragma once
#include <string>

template <typename T>
class Pasajero {
private:
    std::string nombre;
    Interseccion<T>* interseccion;

public:
    Pasajero(std::string nombrePasajero, Interseccion<T>* inter) {
        this->nombre = nombrePasajero;
        this->interseccion = inter;
    }
    ~Pasajero() {
    }
    std::string getNombre() { return nombre; }
    Interseccion<T>* getInterseccion() { return this->interseccion; }

    void actualizarPosicion(Interseccion<T>* nuevaInterseccion) {
        this->interseccion = nuevaInterseccion;
    }
};