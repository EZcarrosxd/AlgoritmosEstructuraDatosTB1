#pragma once
#include "Pasajero.h"
#include "Vehiculo.h"

template <typename T>
class Conductor : public Usuario<T> {
private:
    Pasajero<T>* pasajero;
    Vehiculo* automovil;
    bool disponible;
public:
    Conductor(string nombre, Interseccion<T>* inter) : Usuario<T>(nombre, inter) {
        this->pasajero = nullptr;
        this->automovil = nullptr;
        this->disponible = true;
    }
    Conductor(string nombre, Interseccion<T>* inter, Vehiculo* carro) : Usuario<T>(nombre, inter) {
        this->pasajero = nullptr;
        this->automovil = carro;
    }
    ~Conductor() {
        delete this->pasajero;
        delete this->automovil;
    }

    void setDisponibilidad(bool estado) { this->disponible = estado; }
    bool estaDisponible() { return this->disponible; }
    void setPasajero(Pasajero<T>* pasajero) {
        this->pasajero = pasajero;
    }
    Pasajero<T>* getPasajero(void) {
        return this->pasajero;
    }
    Vehiculo* getAutomovil(void) {
        return this->automovil;
    }
};