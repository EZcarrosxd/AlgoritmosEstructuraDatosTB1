#include <iostream>
#include "Grafo.hpp"
#include "Intersecion.h"
#include "Pasajero.h"
#include "Conductor.h"

int main() {

    srand(time(NULL));
    Grafo<int>* mapaCiudad = new Grafo<int>();
    for (int i = 0; i < 3; i++) {
        mapaCiudad->addInterseccion(to_string(97 + rand() % 26), rand() % 100, rand() % 100);
    }

    mapaCiudad->imprimirRelaciones();

    Conductor<float>* conductor1 = new Conductor<float>("Carlos", -12.046, -77.042, "Punto_A");
    Pasajero* pasajero1 = new Pasajero("Adrian", -12.050, -77.045, "Punto_C");

    std::cout << "El conductor " << conductor1->getNombre()
        << " se encuentra en la interseccion: " << conductor1->getIdInterseccionActual() << std::endl;

    std::cout << "El pasajero " << pasajero1->getNombre()
        << " solicita viaje desde la interseccion: " << pasajero1->getIdInterseccionActual() << std::endl;

    delete mapaCiudad;
    delete conductor1;
    delete pasajero1;

    system("pause");

    return 0;
}
