#pragma once
#include <string>
using namespace std;

template <typename T>
class Calle {
private:
    string id;
    string idInterseccionOrigen;
    string idInterseccionDestino;
    T distanciaMetros;
    T factorTrafico;
public:
    Calle() {
        this->id = "";
        this->idInterseccionDestino = "";
        this->idInterseccionOrigen = "";
        this->distanciaMetros = 0;
        this->factorTrafico = 0;
    }
    Calle(string id, string idO, string idD, T d, T f) {
        this->id = id;
        this->idInterseccionOrigen = idO;
        this->idInterseccionDestino = idD;
        this->distanciaMetros = d;
        this->factorTrafico = f;
    }
    ~Calle() {
    }
    string getId(void) {
        return this->id;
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
    T getFactortrafico(void) {
        return this->factorTrafico;
    }
    void imprimir(void) {
        cout << "Calle " << this->id << " | Origen: " << this->idInterseccionOrigen << " | Destino: " << this->idInterseccionDestino;
    }
};