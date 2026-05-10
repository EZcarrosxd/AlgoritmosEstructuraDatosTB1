#pragma once
#include <fstream>
#include <sstream>
#include <string>
#include "Grafo.hpp"
#include "Bloque de Gestión, Historial y Soporte.h"
#include "Vehiculo.h"
#include "Bloque financiero.h"
#include <set>
#include <iomanip>

template <typename T>
class GestorArchivos {
public:

    static void guardarMapa(Grafo<T>* grafo, std::string archivoInter, std::string archivoCalles) {
        std::ofstream archivoI(archivoInter);
        if (archivoI.is_open()) {
            archivoI << std::fixed << std::setprecision(6);
            for (auto const& par : grafo->getMapaGrafo()) {
                auto inter = par.first;
                archivoI << inter->getId() << " "
                    << inter->getX() << " "
                    << inter->getY() << "\n";
            }
            archivoI.close();
        }
        std::set<std::string> idsGuardados;

        std::ofstream archivoC(archivoCalles);
        if (archivoC.is_open()) {
            archivoC << std::fixed << std::setprecision(6);
            for (auto const& par : grafo->getMapaGrafo()) {
                NodoCalle<T>* actual = par.second->getHead();
                while (actual != nullptr) {
                    Calle<T>& c = actual->valor;
                    if (idsGuardados.find(c.getId()) == idsGuardados.end()) {
                        archivoC << c.getId() << " "
                            << c.getIdInterseccionOrigen() << " "
                            << c.getIdInterseccionDestino() << " "
                            << c.getDistanciaMetros() << "\n";
                        idsGuardados.insert(c.getId());
                    }
                    actual = actual->siguiente;
                }
            }
            archivoC.close();
        }
    }

    static void cargarMapa(Grafo<T>* grafo, std::string archivoInter, std::string archivoCalles) {
        grafo->limpiarMapa();

        std::ifstream archivoI(archivoInter);
        std::string linea;
        if (archivoI.is_open()) {
            while (std::getline(archivoI, linea)) {
                if (linea.empty()) continue;
                std::stringstream ss(linea);
                std::string id;
                T x, y;
                if (ss >> id >> x >> y)
                    grafo->addInterseccion(new Interseccion<T>(id, x, y));
            }
            archivoI.close();
        }

        std::ifstream archivoC(archivoCalles);
        if (archivoC.is_open()) {
            while (std::getline(archivoC, linea)) {
                if (linea.empty()) continue;
                std::stringstream ss(linea);
                std::string idCalle, idO, idD, distStr;
                if (!(ss >> idCalle >> idO >> idD >> distStr)) continue;

                try {
                    T dist = static_cast<T>(std::stod(distStr));
                    auto v1 = grafo->buscarInterseccion(idO);
                    auto v2 = grafo->buscarInterseccion(idD);
                    if (v1 && v2)
                        grafo->addCalleExistente(idCalle, v1, v2, dist);
                }
                catch (const std::exception& e) {
                    std::cerr << "Error al cargar calle [" << idCalle << "]: "
                        << e.what() << std::endl;
                }
            }
            archivoC.close();
        }
    }

    static void guardarPasajeros(ListaDoble<Pasajero<T>*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<Pasajero<T>*>* actual = lista.getInicio();
            while (actual != nullptr) {
                Pasajero<T>* p = actual->elemento;
                archivo << p->getNombre() << " " << p->getInterseccion()->getId() << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarPasajeros(ListaDoble<Pasajero<T>*>& lista, Grafo<T>* grafo, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, nombre, idInter;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (ss >> nombre >> idInter) {
                    Interseccion<T>* inter = grafo->buscarInterseccion(idInter);
                    if (inter != nullptr) {
                        lista.insertarFinal(new Pasajero<T>(nombre, inter));
                    }
                }
            }
            archivo.close();
        }
    }

    static void guardarConductores(ListaDoble<Conductor<T>*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);

        if (archivo.is_open()) {
            for (auto pConductor : lista) {
                archivo << pConductor->getNombre() << " "
                    << pConductor->getInterseccion()->getId() << std::endl;
            }
            archivo.close();
        }
    }

    static void cargarConductores(ListaDoble<Conductor<T>*>& lista, Grafo<T>* grafo, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, nombre, idInter;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (ss >> nombre >> idInter) {
                    Interseccion<T>* inter = grafo->buscarInterseccion(idInter);
                    if (inter != nullptr) {
                        lista.insertarFinal(new Conductor<T>(nombre, inter));
                    }
                }
            }
            archivo.close();
        }
    }

    static void guardarVehiculos(ListaDoble<Vehiculo*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<Vehiculo*>* actual = lista.getInicio();
            while (actual != nullptr) {
                Vehiculo* v = actual->elemento;
                archivo << v->placa << "|" << v->modelo << "|" << v->color << "|"
                    << v->anio << "|" << v->categoria << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarVehiculos(ListaDoble<Vehiculo*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, p, m, c, cat, tempAnio;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, p, '|') && std::getline(ss, m, '|') &&
                    std::getline(ss, c, '|') && std::getline(ss, tempAnio, '|') &&
                    std::getline(ss, cat, '|')) {
                    Vehiculo* nuevo = new Vehiculo();
                    nuevo->placa = p; nuevo->modelo = m; nuevo->color = c;
                    nuevo->anio = std::stoi(tempAnio); nuevo->categoria = cat;
                    lista.insertarFinal(nuevo);
                }
            }
            archivo.close();
        }
    }

    static void guardarHistorial(ListaDoble<HistorialViajes*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<HistorialViajes*>* actual = lista.getInicio();
            while (actual != nullptr) {
                HistorialViajes* h = actual->elemento;
                archivo << h->idHistorial << "," << h->idUsuario << ","
                    << h->totalViajesRealizados << "," << h->fechaUltimaActualizacion << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarHistorial(ListaDoble<HistorialViajes*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, idH, idU, total, fecha;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, idH, ',') && std::getline(ss, idU, ',') &&
                    std::getline(ss, total, ',') && std::getline(ss, fecha, ',')) {
                    HistorialViajes* nuevo = new HistorialViajes();
                    nuevo->idHistorial = idH; nuevo->idUsuario = idU;
                    nuevo->totalViajesRealizados = std::stoi(total);
                    nuevo->fechaUltimaActualizacion = fecha;
                    lista.insertarFinal(nuevo);
                }
            }
            archivo.close();
        }
    }

    static void guardarEstructuraCostos(ListaDoble<EstructuraCostos*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<EstructuraCostos*>* actual = lista.getInicio();
            while (actual != nullptr) {
                EstructuraCostos* ec = actual->elemento;
                archivo << ec->idConfiguracion << "|" << ec->montoBase << "|" << ec->costoPorKilometro << "|"
                    << ec->factorMultiplicadorDinamico << "|" << ec->codigoCupon << "|"
                    << ec->porcentajeDescuento << "|" << ec->montoMaximoDescuento << "|"
                    << ec->fechaExpiracionCupon << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarEstructuraCostos(ListaDoble<EstructuraCostos*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, idC, mB, cK, fM, codC, porD, mMax, fExp;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, idC, '|') && std::getline(ss, mB, '|') && std::getline(ss, cK, '|') &&
                    std::getline(ss, fM, '|') && std::getline(ss, codC, '|') && std::getline(ss, porD, '|') &&
                    std::getline(ss, mMax, '|') && std::getline(ss, fExp, '|')) {
                    EstructuraCostos* nuevo = new EstructuraCostos();
                    nuevo->idConfiguracion = idC; nuevo->montoBase = std::stod(mB);
                    nuevo->costoPorKilometro = std::stod(cK); nuevo->factorMultiplicadorDinamico = std::stod(fM);
                    nuevo->codigoCupon = codC; nuevo->porcentajeDescuento = std::stod(porD);
                    nuevo->montoMaximoDescuento = std::stod(mMax); nuevo->fechaExpiracionCupon = fExp;
                    lista.insertarFinal(nuevo);
                }
            }
            archivo.close();
        }
    }

    static void guardarComprobantes(ListaDoble<ComprobantePago*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<ComprobantePago*>* actual = lista.getInicio();
            while (actual != nullptr) {
                ComprobantePago* cp = actual->elemento;
                archivo << cp->idFactura << "|" << cp->idViaje << "|" << cp->montoTotal << "|"
                    << cp->fechaEmision << "|" << cp->impuestoAplicado << "|" << cp->idMetodo << "|"
                    << cp->tipoMetodo << "|" << cp->proveedor << "|" << cp->estadoVerificacion << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarComprobantes(ListaDoble<ComprobantePago*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, idF, idV, total, fecha, imp, idM, tipo, prov, estado;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, idF, '|') && std::getline(ss, idV, '|') && std::getline(ss, total, '|') &&
                    std::getline(ss, fecha, '|') && std::getline(ss, imp, '|') && std::getline(ss, idM, '|') &&
                    std::getline(ss, tipo, '|') && std::getline(ss, prov, '|') && std::getline(ss, estado, '|')) {
                    ComprobantePago* nuevo = new ComprobantePago();
                    nuevo->idFactura = idF; nuevo->idViaje = idV; nuevo->montoTotal = std::stod(total);
                    nuevo->fechaEmision = fecha; nuevo->impuestoAplicado = std::stod(imp);
                    nuevo->idMetodo = idM; nuevo->tipoMetodo = tipo; nuevo->proveedor = prov;
                    nuevo->estadoVerificacion = (estado == "1");
                    lista.insertarFinal(nuevo);
                }
            }
            archivo.close();
        }
    }

    static void guardarCalificaciones(ListaDoble<Calificacion*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<Calificacion*>* actual = lista.getInicio();
            while (actual != nullptr) {
                Calificacion* c = actual->elemento;
                archivo << c->idCalificacion << "|" << c->idViaje << "|" << c->idEmisor << "|"
                    << c->idReceptor << "|" << c->puntajeEstrellas << "|" << c->comentario << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarCalificaciones(ListaDoble<Calificacion*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, idC, idV, idE, idR, puntos, coment;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, idC, '|') && std::getline(ss, idV, '|') && std::getline(ss, idE, '|') &&
                    std::getline(ss, idR, '|') && std::getline(ss, puntos, '|') && std::getline(ss, coment, '|')) {
                    Calificacion* nueva = new Calificacion();
                    nueva->idCalificacion = idC; nueva->idViaje = idV; nueva->idEmisor = idE;
                    nueva->idReceptor = idR; nueva->puntajeEstrellas = std::stoi(puntos);
                    nueva->comentario = coment;
                    lista.insertarFinal(nueva);
                }
            }
            archivo.close();
        }
    }

    static void guardarReportes(ListaDoble<ReporteIncidente*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<ReporteIncidente*>* actual = lista.getInicio();
            while (actual != nullptr) {
                ReporteIncidente* r = actual->elemento;
                archivo << r->idReporte << "|" << r->idViaje << "|" << r->descripcion << "|"
                    << r->gravedad << "|" << r->estadoResolucion << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarReportes(ListaDoble<ReporteIncidente*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, idR, idV, desc, grav, estado;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, idR, '|') && std::getline(ss, idV, '|') && std::getline(ss, desc, '|') &&
                    std::getline(ss, grav, '|') && std::getline(ss, estado, '|')) {
                    ReporteIncidente* nuevo = new ReporteIncidente();
                    nuevo->idReporte = idR; nuevo->idViaje = idV; nuevo->descripcion = desc;
                    nuevo->gravedad = grav; nuevo->estadoResolucion = (estado == "1");
                    lista.insertarFinal(nuevo);
                }
            }
            archivo.close();
        }
    }

    static void guardarNotificaciones(ListaDoble<Notificacion*>& lista, std::string nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        if (archivo.is_open()) {
            Nodo<Notificacion*>* actual = lista.getInicio();
            while (actual != nullptr) {
                Notificacion* n = actual->elemento;
                archivo << n->idNotificacion << "|" << n->idDestinatario << "|" << n->contenidoMensaje << "|"
                    << n->marcaTiempo << "|" << n->leido << std::endl;
                actual = actual->siguiente;
            }
            archivo.close();
        }
    }

    static void cargarNotificaciones(ListaDoble<Notificacion*>& lista, std::string nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        std::string linea, idN, idD, cont, tiempo, leido;
        if (archivo.is_open()) {
            while (std::getline(archivo, linea)) {
                std::stringstream ss(linea);
                if (std::getline(ss, idN, '|') && std::getline(ss, idD, '|') && std::getline(ss, cont, '|') &&
                    std::getline(ss, tiempo, '|') && std::getline(ss, leido, '|')) {
                    Notificacion* nueva = new Notificacion();
                    nueva->idNotificacion = idN; nueva->idDestinatario = idD; nueva->contenidoMensaje = cont;
                    nueva->marcaTiempo = tiempo; nueva->leido = (leido == "1");
                    lista.insertarFinal(nueva);
                }
            }
            archivo.close();
        }
    }
};