#include <iostream>
#include "Grafo.hpp"
#include "ListaDoble.hpp"
#include "Cola.h"
#include "Pila.h"
#include "Pasajero.h"
#include "Conductor.h"
#include "SolicitudViaje .h"
#include "GestorArchivos.hpp"
#include <Windows.h>
#include <conio.h>
using namespace std;

#define Negro 0
#define Azul 1
#define Verde 2
#define Aguamarina 3
#define Rojo 4
#define Purpura 5
#define Amarillo 6
#define Blanco 7
#define Gris 8
#define Azul_claro 9
#define Verde_claro 10
#define Aguamarina_claro 11
#define Rojo_claro 12
#define Purpura_claro 13
#define Amarillo_claro 14
#define Blanco_brillante 15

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
    int inter, calles, cond;
    string nombre, id1, id2;
    SolicitudViaje nuevaSolicitud;
    Pasajero<int>* pasajero;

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
        cout << "[7]: Respaldar infraestructura vial en disco" << endl;
        cout << "[8]: Restaurar infraestructura vial desde disco" << endl;
        cout << "[0]: Salir" << endl;
        cambiarColor(Rojo_claro);
        cout << "Ingrese una opcion: ";
        cambiarColor(Blanco);
        return;
        };


    GestorArchivos<int>::cargarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");

    GestorArchivos<int>::cargarPasajeros(registroPasajeros, mapaCiudad, "pasajeros.txt");
    GestorArchivos<int>::cargarConductores(registroConductores, mapaCiudad, "conductores.txt");

    historialAcciones.apilar("Sistema inicializado: Datos cargados automaticamente.");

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
            cout << "Ingrese el numero de conductores: ";
            cin >> cond;
            cout << "Mapa generado exitosamente!" << endl;
            break;
        case 2:
            cout << "--- MAPA DE INTERSECCIONES Y CALLES ---" << endl;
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
            cout << "Ingrese el ID de la interseccion de destino: ";
            cin >> id2;
            if (mapaCiudad->buscarInterseccion(id2) == nullptr) {
                cout << "Error. No existe una interseccion con esa ID." << endl;
                break;
            }

            pasajero = new Pasajero<int>(nombre, mapaCiudad->buscarInterseccion(id1));
            registroPasajeros.insertarFinal(pasajero);

            GestorArchivos<int>::guardarPasajeros(registroPasajeros, "pasajeros.txt");

            cout << "Pasajero registrado exitosamente y datos respaldados." << endl;
            historialAcciones.apilar("Sistema iniciado: Entidades registradas y guardadas.");

            nuevaSolicitud.idSolicitud = "SV-001";
            nuevaSolicitud.idPasajero = nombre;
            nuevaSolicitud.idInterseccionOrigen = id1;
            nuevaSolicitud.idInterseccionDestino = id2;
            filaSolicitudes.encolar(nuevaSolicitud);
            historialAcciones.apilar("Nueva solicitud de: " + nombre);

            mapaCiudad->imprimirRutas(id1, id2);
            cambiarColor(Verde);
            mapaCiudad->rutaOptima(id1, id2);
            cambiarColor(Blanco);
            break;
        case 4:
            cout << "\nEstado de la fila de solicitudes:" << endl;
            filaSolicitudes.filtrarSolicitudes(
                [](SolicitudViaje s) { return true; },
                [](SolicitudViaje s) { cout << "Solicitud de " << s.idPasajero << " pendiente." << endl; }
            );
            break;
        case 5:
            mapaCiudad->rutasOrdenadasPorDistancia(id1, id2);
            break;
        case 6:
            cout << "\nHistorial de acciones :" << endl;
            historialAcciones.recorrerHistorial([](string log) {
                cout << "[LOG]: " << log << endl;
                });
            break;
        case 7:
            GestorArchivos<int>::guardarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<int>::guardarPasajeros(registroPasajeros, "pasajeros.txt");
            GestorArchivos<int>::guardarConductores(registroConductores, "conductores.txt");
            cout << "Copia de seguridad del sistema realizada exitosamente." << endl;
            historialAcciones.apilar("Exportacion completa: Mapa, Pasajeros y Conductores.");
            break;

        case 8:
            GestorArchivos<int>::cargarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<int>::cargarPasajeros(registroPasajeros, mapaCiudad, "pasajeros.txt");
            GestorArchivos<int>::cargarConductores(registroConductores, mapaCiudad, "conductores.txt");
            cout << "Restauracion del sistema completada." << endl;
            historialAcciones.apilar("Importacion completa de datos desde disco.");
            break;
        case 0:
            cambiarColor(Amarillo_claro);
            cout << "Finalizando jornada... Guardando todos los cambios." << endl;

            GestorArchivos<int>::guardarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<int>::guardarPasajeros(registroPasajeros, "pasajeros.txt");
            GestorArchivos<int>::guardarConductores(registroConductores, "conductores.txt");

            historialAcciones.apilar("Cierre de sistema: Todos los datos respaldados.");
            cout << "Saliendo... ¡Nos vemos en el proximo partido!" << endl;
            break;
        default:
            cambiarColor(Rojo);
            cout << endl << "Error. Ingrese una opcion valida." << endl;
            break;
        }
        cout << "Presione cualquier tecla para continuar." << endl;
        _getch();
        system("cls");
    } while (opcion != 0);



    delete mapaCiudad;

    return 0;
}