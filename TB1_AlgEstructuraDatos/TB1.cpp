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
    for (int i = 0; i < 6; i++) {
        Interseccion<int>* nuevo = new Interseccion<int>(to_string(1 + rand() % 201), rand() % 100, rand() % 100);
        mapaCiudad->addInterseccion(nuevo);
        ints.push_back(nuevo);
    }
    // Se agregan calles aleatorias
    for (int i = 0; i < 10; i++) {
        int randInd1 = rand() % ints.size();
        int randInd2 = rand() % ints.size();
        if (randInd1 != randInd2) 
            mapaCiudad->addCalle(ints[randInd1], ints[randInd2]);
    }

    mapaCiudad->imprimirRelaciones();

    Conductor<int>* conductor1 = new Conductor<int>("Carlos", ints[4]);
    Pasajero<int>* pasajero1 = new Pasajero<int>("Adrian", ints[0]);

    cout << "El conductor " << conductor1->getNombre()
        << " se encuentra en ";
    conductor1->getInterseccion()->imprimir();
    cout << std::endl;

    std::cout << "El pasajero " << pasajero1->getNombre()
        << " solicita viaje desde  ";
    pasajero1->getInterseccion()->imprimir();
    cout << std::endl;

    delete mapaCiudad;
    delete conductor1;
    delete pasajero1;

    system("pause");

    return 0;
}
