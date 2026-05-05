#include <iostream>
#include "Grafo.hpp"
#include "Pasajero.h"
#include "Conductor.h"

int main() {
    
    Grafo<std::string>* mapaCiudad = new Grafo<std::string>();

    mapaCiudad->añadirVertice("Punto_A");
    mapaCiudad->añadirVertice("Punto_B");
    mapaCiudad->añadirVertice("Punto_C");

    mapaCiudad->añadirArista("Punto_A", "Punto_B");
    mapaCiudad->añadirArista("Punto_C", "Punto_B");
    mapaCiudad->añadirArista("Punto_A", "Punto_C");

    mapaCiudad->imprimirRelaciones();

    Conductor* conductor1 = new Conductor("Carlos", -12.046, -77.042, "Punto_A");
    Pasajero* pasajero1 = new Pasajero("Adrian", -12.050, -77.045, "Punto_C");

    std::cout << "El conductor " << conductor1->getNombre()
        << " se encuentra en la interseccion: " << conductor1->getIdInterseccionActual() << std::endl;

    std::cout << "El pasajero " << pasajero1->getNombre()
        << " solicita viaje desde la interseccion: " << pasajero1->getIdInterseccionActual() << std::endl;

    delete mapaCiudad;
    delete conductor1;
    delete pasajero1;

    return 0;
}
