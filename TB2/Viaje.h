#pragma once
#include <string>

enum class EstadoViaje {
    En_Camino,
    En_Curso,
    Finalizado
};

class Viaje {
public:
    std::string idViaje;
    std::string idPasajero;
    std::string idConductor;
    std::string idInterseccionOrigen;
    std::string idInterseccionDestino;
    EstadoViaje estado;
};