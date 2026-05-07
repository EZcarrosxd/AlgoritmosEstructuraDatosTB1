#include <iostream>
#include "Grafo.hpp"
#include "Intersecion.h"
#include "Pasajero.h"
#include "Conductor.h"
#include <vector>

int main() {

    srand(time(NULL));
    Grafo<int>* mapaCiudad = new Grafo<int>();
    vector<Interseccion<int>*> ints;
    // Se agregan intersecciones aleatorias
    for (int i = 0; i < 5; i++) {
        Interseccion<int>* nuevo = new Interseccion<int>(to_string(97 + rand() % 26), rand() % 100, rand() % 100);
        mapaCiudad->addInterseccion(nuevo);
        ints.push_back(nuevo);
    }
    // Se agregan calles aleatorias
    for (int i = 0; i < 3; i++) {
        int randInd1 = rand() % ints.size();
        int randInd2 = rand() % ints.size();
        if (randInd1 != randInd2) 
            mapaCiudad->addCalle(ints[randInd1], ints[randInd2]);
    }

    mapaCiudad->addCalle(ints[0], ints[1]);
    mapaCiudad->addCalle(ints[1], ints[2]);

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
