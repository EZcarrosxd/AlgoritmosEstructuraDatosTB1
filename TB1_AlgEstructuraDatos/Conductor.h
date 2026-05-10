#pragma once
#include "Usuario.h"

template <typename T>
class Conductor : public Usuario<T> {
public:
    Conductor(std::string nombre, Interseccion<T>* inter) : Usuario<T>(nombre, inter) {
    }
    ~Conductor() {
    }
};
