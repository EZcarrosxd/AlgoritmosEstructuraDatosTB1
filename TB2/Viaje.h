#pragma once
#include <string>
#include <iostream>
using namespace std;

enum class EstadoViaje {
    En_Camino,
    En_Curso,
    Finalizado
};

class Viaje {
public:
    string idViaje;
    string pasajero;       // nombre del pasajero
    string idPasajero;     // identificador del pasajero
    string conductor;      // nombre del conductor
    string idConductor;    // identificador del conductor
    string origen;         // interseccion de origen
    string destino;        // interseccion de destino
    string ruta;           // ruta tomada (secuencia de intersecciones)
    EstadoViaje estado;

    Viaje()
        : idViaje(""), pasajero(""), idPasajero(""), conductor(""),
        idConductor(""), origen(""), destino(""), ruta(""),
        estado(EstadoViaje::En_Camino) {
    }

    Viaje(string idViaje, string pasajero, string idPasajero,
        string conductor, string idConductor,
        string origen, string destino, string ruta,
        EstadoViaje estado = EstadoViaje::En_Camino)
        : idViaje(idViaje), pasajero(pasajero), idPasajero(idPasajero),
        conductor(conductor), idConductor(idConductor),
        origen(origen), destino(destino), ruta(ruta), estado(estado) {
    }

    string estadoTexto() const {
        switch (estado) {
        case EstadoViaje::En_Camino:  return "En camino";
        case EstadoViaje::En_Curso:   return "En curso";
        case EstadoViaje::Finalizado: return "Finalizado";
        }
        return "Desconocido";
    }

    void imprimir() const {
        cout << "Viaje [" << idViaje << "] "
            << pasajero << " (" << idPasajero << ") --> "
            << "Conductor " << conductor << " (" << idConductor << ") | "
            << origen << " -> " << destino
            << " | Ruta: " << ruta
            << " | Estado: " << estadoTexto();
    }
};