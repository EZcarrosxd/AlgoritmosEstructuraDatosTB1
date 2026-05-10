#pragma once
#include "Pasajero.h"
#include "Vehiculo.h"

template <typename T>
class Conductor : public Usuario<T> {
private:
    Pasajero* pasajero;
    Vehiculo* automovil;
public:
    Conductor(string nombre, Interseccion<T>* inter, Vehiculo* carro) : Usuario<T>(nombre, inter) {
        this->pasajero = nullptr;
        this->automovil = carro;
    }
    ~Conductor() {
        delete this->pasajero;
        delete this->automovil;
    }
    void setPasajero(Pasajero* pasajero) {
        this->pasajero = pasajero;
    }
    Pasajero* getPasajero(void) {
        return this->pasajero;
    }
    Vehiculo* getAutomovil(void) {
        return this->automovil;
    }
};