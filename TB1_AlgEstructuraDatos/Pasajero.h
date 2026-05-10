#pragma once
#include "Usuario.h"

template <typename T>
class Pasajero : public Usuario<T> {
public:
    Pasajero(std::string nombre, Interseccion<T>* inter) : Usuario<T>(nombre, inter) {
    }
    ~Pasajero() {
    }
};