#pragma once
#include "Entidad.h"

template <typename T>
class Calle : public Entidad {
private:
    string idInterseccionOrigen;
    string idInterseccionDestino;
    T distanciaMetros;
    T factorTrafico;
public:
    Calle() : Entidad() {
        this->idInterseccionDestino = "";
        this->idInterseccionOrigen = "";
        this->distanciaMetros = 0;
    }
    Calle(string id, string idO, string idD, T d) : Entidad(id) {
        this->id = id;
        this->idInterseccionOrigen = idO;
        this->idInterseccionDestino = idD;
        this->distanciaMetros = d;
    }
    ~Calle() {
    }
    string getIdInterseccionOrigen(void) {
        return this->idInterseccionOrigen;
    }
    string getIdInterseccionDestino(void) {
        return this->idInterseccionDestino;
    }
    T getDistanciaMetros(void) {
        return this->distanciaMetros;
    }
    void imprimir(void) override {
        cout << "Calle " << this->id << " | Origen: " << this->idInterseccionOrigen << " | Destino: " << this->idInterseccionDestino;
    }
};