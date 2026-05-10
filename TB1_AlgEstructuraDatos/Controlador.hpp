#pragma once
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

template <typename T>
class Controlador {
private:
    Grafo<T>* mapaCiudad;
	ListaDoble<Pasajero<T>*> registroPasajeros;
	ListaDoble<Conductor<T>*> registroConductores;
	Cola<SolicitudViaje> filaSolicitudes;
	Pila<string> historialAcciones;
	SolicitudViaje nuevaSolicitud;
    string nombre, id1, id2;
    int inter, calles, cond;
    Pasajero<T>* pasajero;
    Interseccion<T>* interOrigen;
    bool viajeIniciado;
public:
	Controlador() {
        this->mapaCiudad = new Grafo<T>();
        this->viajeIniciado = false;
	}
	~Controlador() {
        delete this->mapaCiudad;
	}
    void cambiarColor(int color) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        auto cambiar = [=](int color) {
            SetConsoleTextAttribute(hConsole, color);
            };
        cambiar(color);
    }
    void imprimirMenu(void) {
        auto imprimir = [=]() {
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
        imprimir();
    }
    void cargarArchivos(void) {
        GestorArchivos<T>::cargarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
        GestorArchivos<T>::cargarPasajeros(registroPasajeros, mapaCiudad, "pasajeros.txt");
        GestorArchivos<T>::cargarConductores(registroConductores, mapaCiudad, "conductores.txt");
        historialAcciones.apilar("Sistema inicializado: Datos cargados automaticamente.");
    }
    void opciones(int opcion) {
        switch (opcion) {
        case 1:
            cout << "Ingrese el numero de intersecciones: ";
            cin >> inter;
            cout << "Ingrese el numero de calles: ";
            cin >> calles;
            mapaCiudad->generarMapa(inter, calles);
            registroPasajeros.recorrer([](Pasajero<T>* p) { delete p; });
            registroPasajeros.limpiar();
            registroConductores.recorrer([](Conductor<T>* c) { delete c; });
            registroConductores.limpiar();
            viajeIniciado = false;

            cout << "Mapa generado exitosamente!" << endl;
            historialAcciones.apilar("Mapa generado con " + to_string(inter) +
                " intersecciones y " + to_string(calles) + " calles.");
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

            interOrigen = mapaCiudad->buscarInterseccion(id1);

            registroPasajeros.recorrer([](Pasajero<T>* p) { delete p; });
            registroPasajeros.limpiar();

            pasajero = new Pasajero<T>(nombre, interOrigen);
            registroPasajeros.insertarFinal(pasajero);

            GestorArchivos<T>::guardarPasajeros(registroPasajeros, "pasajeros.txt");

            cout << "Pasajero registrado exitosamente y datos respaldados." << endl;
            historialAcciones.apilar("Nuevo viaje solicitado por: " + nombre);

            nuevaSolicitud.idSolicitud = "SV-" + to_string(filaSolicitudes.getTamanio() + 1);
            nuevaSolicitud.idPasajero = nombre;
            nuevaSolicitud.idInterseccionOrigen = id1;
            nuevaSolicitud.idInterseccionDestino = id2;
            filaSolicitudes.encolar(nuevaSolicitud);

            mapaCiudad->imprimirRutas(id1, id2);
            cambiarColor(Verde);
            mapaCiudad->rutaOptima(id1, id2);
            cambiarColor(Blanco);
            viajeIniciado = true;
            break;

        case 4:
            cout << "\nEstado de la fila de solicitudes:" << endl;
            filaSolicitudes.filtrarSolicitudes(
                [](SolicitudViaje s) { return true; },
                [](SolicitudViaje s) { cout << "Solicitud de " << s.idPasajero << " pendiente." << endl; }
            );
            break;

        case 5:
            if (this->viajeIniciado) mapaCiudad->rutasOrdenadasPorDistancia(id1, id2);
            else cout << "No se ha iniciado un viaje." << endl;
            break;

        case 6:
            cout << "\nHistorial de acciones:" << endl;
            historialAcciones.recorrerHistorial([](string log) {
                cout << "[LOG]: " << log << endl;
                });
            break;

        case 7:
            GestorArchivos<T>::guardarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<T>::guardarPasajeros(registroPasajeros, "pasajeros.txt");
            GestorArchivos<T>::guardarConductores(registroConductores, "conductores.txt");
            cout << "Copia de seguridad del sistema realizada exitosamente." << endl;
            historialAcciones.apilar("Exportacion completa: Mapa, Pasajeros y Conductores.");
            break;

        case 8:
            registroPasajeros.recorrer([](Pasajero<T>* p) { delete p; });
            registroPasajeros.limpiar();
            registroConductores.recorrer([](Conductor<T>* c) { delete c; });
            registroConductores.limpiar();
            viajeIniciado = false;

            GestorArchivos<T>::cargarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<T>::cargarPasajeros(registroPasajeros, mapaCiudad, "pasajeros.txt");
            GestorArchivos<T>::cargarConductores(registroConductores, mapaCiudad, "conductores.txt");
            cout << "Restauracion del sistema completada." << endl;
            historialAcciones.apilar("Importacion completa de datos desde disco.");
            break;

        case 0:
            cambiarColor(Amarillo_claro);
            cout << "Finalizando jornada... Guardando todos los cambios." << endl;
            GestorArchivos<T>::guardarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<T>::guardarPasajeros(registroPasajeros, "pasajeros.txt");
            GestorArchivos<T>::guardarConductores(registroConductores, "conductores.txt");
            historialAcciones.apilar("Cierre de sistema: Todos los datos respaldados.");
            cout << "Sistema cerrado correctamente." << endl;
            break;

        default:
            cambiarColor(Rojo);
            cout << endl << "Error. Ingrese una opcion valida." << endl;
            break;
        }

        cambiarColor(Blanco);
        cout << "Presione cualquier tecla para continuar." << endl;
        _getch();
        system("cls");
    }
};