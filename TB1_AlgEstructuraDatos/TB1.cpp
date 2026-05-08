#include <iostream>
#include "Grafo.hpp"
#include "ListaDoble.hpp"
#include "Cola.h"
#include "Pila.h"
#include "Pasajero.h"
#include "Conductor.h"
#include "SolicitudViaje .h"
#include <Windows.h>
#include <conio.h>
using namespace std;

#define Negro              0
#define Azul               1
#define Verde              2
#define Aguamarina         3
#define Rojo               4
#define Purpura            5
#define Amarillo           6
#define Blanco             7
#define Gris               8
#define Azul_claro         9
#define Verde_claro        10
#define Aguamarina_claro   11
#define Rojo_claro         12
#define Purpura_claro      13
#define Amarillo_claro     14
#define Blanco_brillante   15

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
auto cambiarColor = [=](int color) {
    SetConsoleTextAttribute(hConsole, color);
    return;
    };


int main() {
    srand(time(NULL));
    Grafo<int>* mapaCiudad = new Grafo<int>();
    ListaDoble<Pasajero<int>*> registroPasajeros;
    ListaDoble<Conductor<int>*> registroConductores;
    Cola<SolicitudViaje> filaSolicitudes;
    Pila<string> historialAcciones;
    int opcion = 0;
    int inter, calles;
    string nombre, id1, id2;

    auto imprimirMenu = []() {
        cambiarColor(Blanco);
        cout << endl << " /$$   /$$ /$$" << endl;
        cout << "| $$  | $$| $$" << endl;
        cout << "| $$  | $$| $$$$$$$   /$$$$$$   /$$$$$$" << endl;
        cout << "| $$  | $$| $$__  $$ /$$__  $$ /$$__  $$" << endl;
        cout << "| $$  | $$| $$  \\ $$| $$$$$$$$| $$  \\__/" << endl;
        cout << "| $$  | $$| $$  | $$| $$_____/| $$" << endl;
        cout << "|  $$$$$$/| $$$$$$$/|  $$$$$$$| $$" << endl;
        cout << " \\______/ |_______/  \\_______/|__/" << endl;
        cout << endl;
        cambiarColor(Azul_claro);
        cout << endl << "MENU DE OPCIONES:" << endl;
        cambiarColor(Aguamarina_claro);
        cout << "[1]: Generar nuevo mapa" << endl;
        cout << "[2]: Mostrar mapa" << endl;
        cout << "[3]: Iniciar viaje" << endl;
        cout << "[4]: Mostrar estado de viajes" << endl;
        cout << "[5]: Ordenar rutas por distancia" << endl;
        cout << "[6]: Mostrar historial de acciones" << endl;
        cout << "[0]: Salir" << endl;
        cambiarColor(Rojo_claro);
        cout << "Ingrese una opcion: ";
        cambiarColor(Blanco);
        return;
        };

    do {
        imprimirMenu();
        cin >> opcion;
        switch (opcion) {
        case 1:
            cout << "Ingrese el numero de intersecciones: ";
            cin >> inter;
            cout << "Ingrese el numero de calles: ";
            cin >> calles;
            mapaCiudad->generarMapa(inter, calles);
            break;
        case 2:
            cout << "--- PLATAFORMA DE TRANSPORTE ---" << endl;
            mapaCiudad->imprimirRelaciones();
            break;
        case 3:
            cout << "Ingrese su nombre: ";
            cin >> nombre;
            cout << "Ingrese el ID de la interseccion donde se encuentra: ";
            cin >> id1;
            if (mapaCiudad->buscarInterseccion(id1) == nullptr) {
                cout << "Error. No existe una interseccion con esa ID." << endl;
                break;
            }
            else {
                Pasajero<int>* pasajero = new Pasajero<int>(nombre, mapaCiudad->buscarInterseccion(id1));
                registroPasajeros.insertarFinal(pasajero);
                cout << "Pasajero registrado exitosamente." << endl;
            }
            cout << "Ingrese el ID de la interseccion de destino: ";
            cin >> id2;
            if (mapaCiudad->buscarInterseccion(id2) == nullptr) {
                cout << "Error. No existe una interseccion con esa ID." << endl;
                break;
            }
            else {
                historialAcciones.apilar("Sistema iniciado: Entidades registradas.");
                SolicitudViaje nuevaSolicitud;
                nuevaSolicitud.idSolicitud = "SV-001";
                nuevaSolicitud.idPasajero = nombre;
                nuevaSolicitud.idInterseccionOrigen = id1;
                nuevaSolicitud.idInterseccionDestino = id2;
                filaSolicitudes.encolar(nuevaSolicitud);
                historialAcciones.apilar("Nueva solicitud de: " + nombre);
            }
            break;
        case 4:
            cout << "\nEstado de la fila de solicitudes:" << endl;
            filaSolicitudes.filtrarSolicitudes(
                [](SolicitudViaje s) { return true; },
                [](SolicitudViaje s) { cout << "Solicitud de " << s.idPasajero << " pendiente." << endl; }
            );
            break;
        case 5:
            break;
        case 6:
            cout << "\nHistorial de acciones :" << endl;
            historialAcciones.recorrerHistorial([](string log) {
                cout << "[LOG]: " << log << endl;
                });
            break;
        case 0:
            cout << "Saliendo..." << endl;
            break;
        default:
            cambiarColor(Rojo);
            cout << endl << "Error. Ingrese una opcion valida." << endl;
            break;
        }
        cout << "Presione cualquier tecla para continuar." << endl;
        _getch();
    } while (opcion != 0);

    delete mapaCiudad;

    return 0;
}