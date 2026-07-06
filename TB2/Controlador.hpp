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
#include "HashTable.hpp"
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
    TablaViajes tablaViajes;
    int contadorViajes;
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
        this->contadorViajes = 0;
    }
    ~Controlador() {
        delete this->mapaCiudad;
    }
    void cambiarColor(int color) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        // Lambda 1: Cambiar color
        auto cambiar = [=](int color) {
            SetConsoleTextAttribute(hConsole, color);
            };
        cambiar(color);
    }
    void imprimirMenu(void) {
        // Lambda 2: Imprimir el men� principal
        auto imprimir = [=]() {
            System::Console::ForegroundColor = System::ConsoleColor::White;
            cout << endl << " /$$   /$$ /$$" << endl;
            cout << "| $$  | $$| $$" << endl;
            cout << "| $$  | $$| $$$$$$$   /$$$$$$   /$$$$$$" << endl;
            cout << "| $$  | $$| $$__  $$ /$$__  $$ /$$__  $$" << endl;
            cout << "| $$  | $$| $$  \\ $$| $$$$$$$$| $$  \\__/" << endl;
            cout << "| $$  | $$| $$  | $$| $$_____/| $$" << endl;
            cout << "|  $$$$$$/| $$$$$$$/|  $$$$$$$| $$" << endl;
            cout << " \\______/ |_______/  \\_______/|__/" << endl;
            cout << endl;
            System::Console::ForegroundColor = System::ConsoleColor::Blue;
            cout << endl << "MENU DE OPCIONES:" << endl;
            System::Console::ForegroundColor = System::ConsoleColor::Cyan;
            cout << "[1]: Generar nuevo mapa" << endl;
            cout << "[2]: Mostrar mapa" << endl;
            cout << "[3]: Iniciar viaje" << endl;
            cout << "[4]: Buscar viaje por nombre de pasajero" << endl;
            cout << "[5]: Ordenar rutas por distancia (Merge Sort)" << endl;
            cout << "[6]: Mostrar historial de acciones" << endl;
            cout << "[7]: Respaldar infraestructura vial en disco" << endl;
            cout << "[8]: Restaurar infraestructura vial desde disco" << endl;
            cout << "[9]: Generar Dataset Masivo" << endl;
            cout << "[10]: Mostrar tabla hash de viajes registrados" << endl;
            cout << "[11]: Mostrar distancias de rutas ordenadas (Arbol Binario - in order)" << endl;
            cout << "[12]: Mostrar matriz y lista de adyacencia de intersecciones" << endl;
            cout << "[13]: Ordenar rutas por distancia (Shell Sort)" << endl;
            cout << "[14]: Ordenar rutas por distancia (Quick Sort)" << endl;
            cout << "[0]: Salir" << endl;
            System::Console::ForegroundColor = System::ConsoleColor::Red;
            cout << "Ingrese una opcion: ";
            System::Console::ForegroundColor = System::ConsoleColor::White;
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
        {
            cout << "Ingrese el numero de intersecciones: ";
            cin >> inter;
            cout << "Ingrese el numero de calles: ";
            cin >> calles;

            mapaCiudad->generarMapa(inter, calles);

            // Lambda 3: Eliminar pasajeros
            registroPasajeros.recorrer([](Pasajero<T>* p) { delete p; });
            registroPasajeros.limpiar();

            // Lambda 4: Eliminar conductores
            registroConductores.recorrer([](Conductor<T>* c) { delete c; });
            registroConductores.limpiar();


            string nombres[] = { "Juan Perez", "Carlos Mendoza", "Luis Rodriguez", "Miguel Garcia", "Jorge Chavez" };
            string modelos[] = { "Toyota Yaris", "Kia Rio", "Hyundai Accent", "Nissan Sentra", "Chevrolet Sail" };

            for (int i = 0; i < 5; i++) {
                string idInter = to_string((rand() % inter) + 1);
                Interseccion<T>* punto = mapaCiudad->buscarInterseccion(idInter);

                if (punto != nullptr) {
                    Vehiculo* v = new Vehiculo("PLAT-" + nombres[i], modelos[i], "Gris", 2026, "Premium");
                    Conductor<T>* cond = new Conductor<T>(nombres[i], punto, v);
                    registroConductores.insertarFinal(cond);
                }
            }

            cambiarColor(Verde_claro);
            cout << "\n[SISTEMA]: Mapa generado" << endl;

            GestorArchivos<T>::guardarConductores(registroConductores, "conductores.txt");

            viajeIniciado = false;
            historialAcciones.apilar("Mapa y conductores generados y respaldados en disco.");
            break;
        }
        case 2:
            cout << "--- MAPA DE INTERSECCIONES Y CALLES ---" << endl;
            mapaCiudad->imprimirRelaciones();
            break;

        case 3:
        {
            cout << "--- INICIAR NUEVO VIAJE ---" << endl;
            cout << "Ingrese su nombre: ";
            cin >> nombre;

            cout << "Ingrese el ID de la interseccion de origen: ";
            cin >> id1;
            interOrigen = mapaCiudad->buscarInterseccion(id1);
            if (interOrigen == nullptr) {
                cambiarColor(Rojo);
                cout << "Error: La interseccion de origen no existe." << endl;
                break;
            }

            cout << "Ingrese el ID de la interseccion de destino: ";
            cin >> id2;
            if (mapaCiudad->buscarInterseccion(id2) == nullptr) {
                cambiarColor(Rojo);
                cout << "Error: La interseccion de destino no existe." << endl;
                break;
            }

            pasajero = new Pasajero<T>(nombre, interOrigen);
            registroPasajeros.insertarFinal(pasajero);
            GestorArchivos<T>::guardarPasajeros(registroPasajeros, "pasajeros.txt");

            nuevaSolicitud.idSolicitud = "SV-" + to_string(filaSolicitudes.getTamanio() + 1);
            nuevaSolicitud.idPasajero = nombre;
            nuevaSolicitud.idInterseccionOrigen = id1;
            nuevaSolicitud.idInterseccionDestino = id2;
            filaSolicitudes.encolar(nuevaSolicitud);

            Conductor<T>* asignado = buscarConductorCercano(interOrigen);

            if (asignado != nullptr) {
                cambiarColor(Verde_claro);
                cout << "\n[SISTEMA]: Conductor encontrado!" << endl;
                cout << "Asignado: " << asignado->getNombre() << " en camino." << endl;

                asignado->setDisponibilidad(false);
                asignado->setPasajero(pasajero);
                filaSolicitudes.desencolar();

                cambiarColor(Blanco);
                mapaCiudad->imprimirRutas(id1, id2);
                cambiarColor(Verde);
                mapaCiudad->rutaOptima(id1, id2);

                contadorViajes++;
                string idViaje = "V-" + to_string(contadorViajes);
                string ruta = "[" + id1 + "] -> [" + id2 + "]";
                Viaje viaje(
                    idViaje,
                    nombre,                       // nombre del pasajero
                    pasajero->getNombre(),        // id del pasajero
                    asignado->getNombre(),        // nombre del conductor
                    asignado->getNombre(),        // id del conductor
                    id1,                          // origen
                    id2,                          // destino
                    ruta,                         // ruta
                    EstadoViaje::En_Curso
                );
                tablaViajes.registrarViaje(viaje);

                cambiarColor(Verde_claro);
                cout << "\n[SISTEMA]: Viaje " << idViaje << " registrado en la tabla de viajes." << endl;

                historialAcciones.apilar("Viaje iniciado: " + nombre + " asignado a " + asignado->getNombre());
            }
            else {
                cambiarColor(Amarillo);
                cout << "\n[SISTEMA]: No hay conductores disponibles en este momento." << endl;
                cout << "Tu solicitud ha sido guardada en la fila de espera." << endl;

                historialAcciones.apilar("Solicitud en cola de espera: " + nombre);
            }

            viajeIniciado = true;
            break;
        }

        case 4:
        {
            cout << "--- BUSCAR VIAJE POR NOMBRE DE PASAJERO ---" << endl;
            if (tablaViajes.totalViajes() == 0) {
                cambiarColor(Amarillo);
                cout << "No hay viajes registrados todavia." << endl;
                break;
            }
            string nombreBuscado;
            cout << "Ingrese el nombre del pasajero: ";
            cin >> nombreBuscado;

            cout << "\nResultados para \"" << nombreBuscado << "\":" << endl;
            int encontrados = tablaViajes.buscarPorPasajero(nombreBuscado);

            if (encontrados == 0) {
                cambiarColor(Rojo);
                cout << "No se encontraron viajes para ese pasajero." << endl;
            }
            else {
                cambiarColor(Verde_claro);
                cout << "Total de viajes encontrados: " << encontrados << endl;
            }
            historialAcciones.apilar("Busqueda de viajes del pasajero: " + nombreBuscado);
            break;
        }

        case 5:
            if (this->viajeIniciado) mapaCiudad->rutasOrdenadasPorDistancia(id1, id2);
            else cout << "No se ha iniciado un viaje." << endl;
            break;

        case 6:
            cout << "\nHistorial de acciones:" << endl;
            historialAcciones.recorrerHistorial(
                // Lambda 5: Imprimir historial de acciones
                [](string log) { cout << "[LOG]: " << log << endl; });
            break;

        case 7:
            GestorArchivos<T>::guardarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<T>::guardarPasajeros(registroPasajeros, "pasajeros.txt");
            GestorArchivos<T>::guardarConductores(registroConductores, "conductores.txt");
            cout << "Copia de seguridad del sistema realizada exitosamente." << endl;
            historialAcciones.apilar("Exportacion completa: Mapa, Pasajeros y Conductores.");
            break;

        case 8:
            registroPasajeros.recorrer(
                // Lambda 6: Eliminar pasajeros
                [](Pasajero<T>* p) { delete p; }
            );
            registroPasajeros.limpiar();
            registroConductores.recorrer(
                // Lambda 7: Eliminar conductores
                [](Conductor<T>* c) { delete c; }
            );
            registroConductores.limpiar();
            viajeIniciado = false;

            GestorArchivos<T>::cargarMapa(mapaCiudad, "intersecciones.txt", "calles.txt");
            GestorArchivos<T>::cargarPasajeros(registroPasajeros, mapaCiudad, "pasajeros.txt");
            GestorArchivos<T>::cargarConductores(registroConductores, mapaCiudad, "conductores.txt");
            cout << "Restauracion del sistema completada." << endl;
            historialAcciones.apilar("Importacion completa de datos desde disco.");
            break;
        case 9:
            generarDataset();
            break;
        case 10:
        {
            cout << "--- TABLA HASH DE VIAJES REGISTRADOS ---" << endl;
            if (tablaViajes.totalViajes() == 0) {
                cambiarColor(Amarillo);
                cout << "No hay viajes registrados todavia." << endl;
            }
            else {
                cambiarColor(Aguamarina_claro);
                tablaViajes.imprimirTodos();
                cambiarColor(Verde_claro);
                cout << "Total de viajes registrados: " << tablaViajes.totalViajes() << endl;
            }
            historialAcciones.apilar("Se mostro la tabla hash de viajes registrados.");
            break;
        }
        case 11:
            cout << "Distancias de rutas en Arbol Binario (In-Orden): " << endl;
            if (this->viajeIniciado) {
                cambiarColor(Verde_claro);
                mapaCiudad->distanciasEnArbol(id1, id2);
                historialAcciones.apilar("Se mostraron las distancias de rutas ordenadas (Arbol Binario).");
            }
            else {
                cambiarColor(Amarillo);
                cout << "No se ha iniciado un viaje. Inicie un viaje (opcion 3) para definir origen y destino." << endl;
            }
            break;
        case 12:
            cout << "Matriz de Adyacencia de Intersecciones: " << endl;
            cambiarColor(Rojo_claro);
            mapaCiudad->imprimirMatrizAdyacencia();
            cambiarColor(Blanco);
            cout << "Lista de Adyacencia de Intersecciones: " << endl;
            cambiarColor(Rojo_claro);
            mapaCiudad->imprimirListaAdyacencia();
            historialAcciones.apilar("Se mostro la matriz y la lista de adyacencia de intersecciones.");
            break;
        case 13:
            if (this->viajeIniciado) {
                mapaCiudad->rutasOrdenadasPorDistanciaShellSort(id1, id2);
                historialAcciones.apilar("Se ordenaron las rutas por distancia usando Shell Sort.");
            }
            else {
                cout << "No se ha iniciado un viaje." << endl;
            }
            break;
        case 14:
            if (this->viajeIniciado) {
                mapaCiudad->rutasOrdenadasPorDistanciaQuickSort(id1, id2);
                historialAcciones.apilar("Se ordenaron las rutas por distancia usando Quick Sort.");
            }
            else {
                cout << "No se ha iniciado un viaje." << endl;
            }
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

    Conductor<T>* buscarConductorCercano(Interseccion<T>* origen) {
        Conductor<T>* mejorOpcion = nullptr;
        T distanciaMinima = -1;

        registroConductores.recorrer(
            // Lambda 8: Elegir conductor con menor distancia al pasajero
            [&](Conductor<T>* c) {
                if (c->estaDisponible() && c->getPasajero() == nullptr) {
                    T dx = c->getInterseccion()->getX() - origen->getX();
                    T dy = c->getInterseccion()->getY() - origen->getY();
                    T dist = sqrt(pow(dx, 2) + pow(dy, 2));

                    if (distanciaMinima == -1 || dist < distanciaMinima) {
                        distanciaMinima = dist;
                        mejorOpcion = c;
                    }
                }
            });
        return mejorOpcion;
    }

    void generarDataset() {
        mapaCiudad->generarMapa(50, 100);
        // Lambda 9: Eliminar pasajeros
        registroPasajeros.recorrer([](Pasajero<T>* p) { delete p; });
        registroPasajeros.limpiar();
        // Lambda 10: Eliminar conductores
        registroConductores.recorrer([](Conductor<T>* c) { delete c; });
        registroConductores.limpiar();


        string nombres[] = { "Juan Perez", "Carlos Mendoza", "Luis Rodriguez", "Miguel Garcia", "Jorge Chavez" };
        string modelos[] = { "Toyota Yaris", "Kia Rio", "Hyundai Accent", "Nissan Sentra", "Chevrolet Sail" };

        for (int i = 0; i < 5; i++) {
            string idInter = to_string((rand() % inter) + 1);
            Interseccion<T>* punto = mapaCiudad->buscarInterseccion(idInter);

            if (punto != nullptr) {
                Vehiculo* v = new Vehiculo("PLAT-" + nombres[i], modelos[i], "Gris", 2026, "Premium");
                Conductor<T>* cond = new Conductor<T>(nombres[i], punto, v);
                registroConductores.insertarFinal(cond);
            }
        }
        cambiarColor(Blanco);
    }
};