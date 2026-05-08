#include <iostream>
#include <vector>
#include "Grafo.hpp"
#include "ListaDoble.hpp"
#include "Cola.h"
#include "Pila.h"
#include "Pasajero.h"
#include "Conductor.h"
#include "SolicitudViaje .h"

using namespace std;

int main() {
    srand(time(NULL));

    Grafo<int>* mapaCiudad = new Grafo<int>();
    vector<Interseccion<int>*> ints;

    for (int i = 0; i < 6; i++) {
        Interseccion<int>* nuevo = new Interseccion<int>(to_string(i + 1), rand() % 100, rand() % 100);
        mapaCiudad->addInterseccion(nuevo); 
        ints.push_back(nuevo);
    }

    for (int i = 0; i < 10; i++) {
        int r1 = rand() % ints.size();
        int r2 = rand() % ints.size();
        if (r1 != r2)
            mapaCiudad->addCalle(ints[r1], ints[r2]);
    }

    ListaDoble<Pasajero<int>*> registroPasajeros;
    ListaDoble<Conductor<int>*> registroConductores;
    Cola<SolicitudViaje> filaSolicitudes;
    Pila<string> historialAcciones;

    Conductor<int>* conductor1 = new Conductor<int>("Carlos", ints[4]);
    Pasajero<int>* pasajero1 = new Pasajero<int>("Adrian", ints[0]);

    registroConductores.insertarFinal(conductor1); 
    registroPasajeros.insertarFinal(pasajero1);

    historialAcciones.apilar("Sistema iniciado: Entidades registradas.");
 
    cout << "--- PLATAFORMA DE TRANSPORTE ---" << endl;
    mapaCiudad->imprimirRelaciones();

    SolicitudViaje nuevaSolicitud;
    nuevaSolicitud.idSolicitud = "SV-001";
    nuevaSolicitud.idPasajero = pasajero1->getNombre();
    nuevaSolicitud.idInterseccionOrigen = pasajero1->getInterseccion()->getId();
    nuevaSolicitud.idInterseccionDestino = ints[5]->getId();

    filaSolicitudes.encolar(nuevaSolicitud);
    historialAcciones.apilar("Nueva solicitud de: " + pasajero1->getNombre());

    cout << "\nHistorial de acciones :" << endl;
    historialAcciones.recorrerHistorial([](string log) {
        cout << "[LOG]: " << log << endl;
        });

    cout << "\nEstado de la fila de solicitudes:" << endl;
    filaSolicitudes.filtrarSolicitudes(
        [](SolicitudViaje s) { return true; },
        [](SolicitudViaje s) { cout << "Solicitud de " << s.idPasajero << " pendiente." << endl; }
    );

    delete mapaCiudad;

    delete conductor1;
    delete pasajero1;

	system("pause");
    return 0;
}