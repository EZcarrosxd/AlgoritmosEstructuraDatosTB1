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
    }
    Calle(string id, string idO, string idD, T d) {
        this->id = id;
        this->idInterseccionOrigen = idO;
        this->idInterseccionDestino = idD;
        this->distanciaMetros = d;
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
    void imprimir(void) {
        cout << "Calle " << this->id << " | Origen: " << this->idInterseccionOrigen << " | Destino: " << this->idInterseccionDestino;
    }
};