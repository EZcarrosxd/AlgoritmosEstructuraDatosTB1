#pragma once
#include <string>

template <typename T>
class Calle {
public:
    std::string idCalle;
    std::string idInterseccionOrigen;
    std::string idInterseccionDestino;
    T distanciaMetros;
    T factorTrafico;
};