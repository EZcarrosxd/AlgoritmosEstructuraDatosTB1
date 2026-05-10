#pragma once
#include <string>
using namespace std;

class Vehiculo {
private:
    string placa;
    string modelo;
    string color;
    int anio;
    string categoria;
public:
    Vehiculo() : placa(""), modelo(""), color(""), anio(0), categoria("") {}
    Vehiculo(string placa, string modelo, string color, int anio, string categoria) {
        this->placa = placa;
        this->modelo = modelo;
        this->color = color;
        this->anio = anio;
        this->categoria = categoria;
    }
    ~Vehiculo() {
    }
    string getPlaca(void) {
        return this->placa;
    }
    string getModelo(void) {
        return this->modelo;
    }
    string getColor(void) {
        return this->color;
    }
    int getAnio(void) {
        return this->anio;
    }
    string getCategoria(void) {
        return this->categoria;
    }
};