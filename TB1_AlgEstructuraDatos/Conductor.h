#pragma once
#include "Usuario.h"
#include "Vehiculo.h"

template <typename T>
class Conductor : public Usuario<T> {
private:
    Usuario* pasajero;
    Vehiculo* automovil;
public:
    Conductor(std::string nombre, Interseccion<T>* inter) : Usuario<T>(nombre, inter) {
    }
    ~Conductor() {
    }
};
