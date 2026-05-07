#pragma once
#include <string>

class Calle {
public:
    std::string idCalle;
    std::string idInterseccionOrigen;
    std::string idInterseccionDestino;
    double distanciaMetros;
    double factorTrafico;
};