#pragma once
#include "ListaEnlazada.hpp"
#include "ListaDoble.hpp"
#include "Intersecion.h"
#include <iostream>
#include <map>
#include <cmath>
#include <limits>

template <typename T>
class Grafo {
private:
    map<Interseccion<T>*, ListaEnlazadaCalles<T>*> mapaGrafo;

    using Paso = pair<Interseccion<T>*, Calle<T>>;

    struct Ruta {
        T distanciaTotal;
        ListaDoble<Paso>* camino;
        Ruta() : distanciaTotal(0), camino(nullptr) {}
    };

    void dfsRecolectar(
        Interseccion<T>* actual,
        Interseccion<T>* destino,
        map<Interseccion<T>*, bool>& visitados,
        ListaDoble<Paso>& rutaActual,
        T distanciaAcumulada,
        ListaDoble<Ruta>& todasLasRutas
    ) {
        if (actual == destino) {
            Ruta nuevaRuta;
            nuevaRuta.distanciaTotal = distanciaAcumulada;
            nuevaRuta.camino = new ListaDoble<Paso>();

            Nodo<Paso>* aux = rutaActual.getInicio();
            while (aux != nullptr) {
                nuevaRuta.camino->insertarFinal(aux->elemento);
                aux = aux->siguiente;
            }

            todasLasRutas.insertarFinal(nuevaRuta);
            return;
        }

        visitados[actual] = true;

        NodoCalle<T>* nodo = this->mapaGrafo[actual]->getHead();
        while (nodo != nullptr) {
            Calle<T>& calle = nodo->valor;

            string idVecino = (calle.getIdInterseccionOrigen() == actual->getId())
                ? calle.getIdInterseccionDestino()
                : calle.getIdInterseccionOrigen();

            Interseccion<T>* vecino = buscarInterseccion(idVecino);

            if (vecino != nullptr && !visitados[vecino]) {
                rutaActual.insertarFinal({ vecino, calle });

                dfsRecolectar(vecino, destino, visitados, rutaActual,
                    distanciaAcumulada + calle.getDistanciaMetros(),
                    todasLasRutas);

                rutaActual.eliminarFinal();
            }
            nodo = nodo->siguiente;
        }

        visitados[actual] = false;
    }

    void mergeSortRutas(Ruta* rutas, int izq, int der) {
        if (izq >= der) return;

        int mid = izq + (der - izq) / 2;

        mergeSortRutas(rutas, izq, mid);
        mergeSortRutas(rutas, mid + 1, der);

        Ruta* temp = new Ruta[der - izq + 1];
        int i = izq, j = mid + 1, k = 0;

        while (i <= mid && j <= der) {
            if (rutas[i].distanciaTotal <= rutas[j].distanciaTotal)
                temp[k++] = rutas[i++];
            else
                temp[k++] = rutas[j++];
        }
        while (i <= mid) temp[k++] = rutas[i++];
        while (j <= der)  temp[k++] = rutas[j++];

        for (int p = 0; p < k; p++)
            rutas[izq + p] = temp[p];

        delete[] temp;
    }

    void imprimirRuta(int numero, Ruta& ruta) {
        cout << "--- Ruta #" << numero
            << " | Distancia total: " << ruta.distanciaTotal << " m ---" << endl;

        Nodo<Paso>* actual = ruta.camino->getInicio();
        if (actual != nullptr) {
            cout << "  [" << actual->elemento.first->getId() << "]";
            actual = actual->siguiente;

            while (actual != nullptr) {
                Calle<T> c = actual->elemento.second;
                cout << " --[Calle " << c.getId()
                    << ", dist: " << c.getDistanciaMetros() << " m]--> "
                    << "[" << actual->elemento.first->getId() << "]";
                actual = actual->siguiente;
            }
        }
        cout << endl << endl;
    }

    bool recolectarRutas(string idOrigen, string idDestino, ListaDoble<Ruta>& todasLasRutas) {
        Interseccion<T>* origen = buscarInterseccion(idOrigen);
        Interseccion<T>* destino = buscarInterseccion(idDestino);

        if (origen == nullptr) {
            cout << "Interseccion origen '" << idOrigen << "' no encontrada." << endl;
            return false;
        }
        if (destino == nullptr) {
            cout << "Interseccion destino '" << idDestino << "' no encontrada." << endl;
            return false;
        }
        if (origen == destino) {
            cout << "Origen y destino son el mismo vertice." << endl;
            return false;
        }

        map<Interseccion<T>*, bool> visitados;
        for (auto& par : this->mapaGrafo)
            visitados[par.first] = false;

        ListaDoble<Paso> rutaActual;
        rutaActual.insertarFinal({ origen, Calle<T>() });

        dfsRecolectar(origen, destino, visitados, rutaActual, T(0), todasLasRutas);

        if (todasLasRutas.estaVacio()) {
            cout << "No existe ninguna ruta entre los vertices indicados." << endl;
            return false;
        }

        return true;
    }

    void liberarRutas(ListaDoble<Ruta>& rutas) {
        Nodo<Ruta>* aux = rutas.getInicio();
        while (aux != nullptr) {
            delete aux->elemento.camino;
            aux = aux->siguiente;
        }
    }

public:
    Grafo() {}

    ~Grafo() {
        limpiarMapa();
    }

    void addInterseccion(Interseccion<T>* nuevo) {
        this->mapaGrafo[nuevo] = new ListaEnlazadaCalles<T>();
    }

    void addCalle(Interseccion<T>* vertice1, Interseccion<T>* vertice2) {
        string id = to_string(1 + rand() % 201);
        T distancia = sqrt(pow((vertice1->getX() - vertice2->getX()), 2) + pow((vertice1->getY() - vertice2->getY()), 2));
        Calle<T> calle(id, vertice1->getId(), vertice2->getId(), distancia);
        this->mapaGrafo[vertice1]->addLast(calle);
        this->mapaGrafo[vertice2]->addLast(calle);
    }

    void imprimirRelaciones(void) {
        for (auto elemento : this->mapaGrafo) {
            elemento.first->imprimir();
            cout << ": " << endl;
            elemento.second->imprimirElementos();
            cout << endl;
        }
    }

    void generarMapa(int intersecciones, int calles) {
        this->mapaGrafo.clear();

        Interseccion<T>** ints = new Interseccion<T>*[intersecciones];
        for (int i = 0; i < intersecciones; i++) {
            Interseccion<int>* nuevo = new Interseccion<int>(to_string(i + 1), rand() % 100, rand() % 100);
            addInterseccion(nuevo);
            ints[i] = nuevo;
        }

        for (int i = 0; i < calles; i++) {
            int r1, r2;
            r1 = rand() % intersecciones;
            do {
                r2 = rand() % intersecciones;
            } while (r1 == r2);
            addCalle(ints[r1], ints[r2]);
        }
        delete[] ints;
    }

    Interseccion<T>* buscarInterseccion(string id) {
        for (auto elemento : this->mapaGrafo) {
            if (elemento.first->getId() == id) {
                return elemento.first;
            }
        }
        return nullptr;
    }

    void imprimirRutas(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino << "] ===" << endl;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        int i = 1;
        while (actual != nullptr) {
            imprimirRuta(i++, actual->elemento);
            actual = actual->siguiente;
        }

        cout << "Total de rutas encontradas: " << todasLasRutas.getCantidad() << endl;
        liberarRutas(todasLasRutas);
    }

    void rutaOptima(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        Ruta* optima = &(actual->elemento);

        while (actual != nullptr) {
            if (actual->elemento.distanciaTotal < optima->distanciaTotal) {
                optima = &(actual->elemento);
            }
            actual = actual->siguiente;
        }

        cout << "=== Ruta optima de [" << idOrigen << "] a [" << idDestino << "] ===" << endl;
        imprimirRuta(1, *optima);

        liberarRutas(todasLasRutas);
    }

    void rutasOrdenadasPorDistancia(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        int n = todasLasRutas.getCantidad();
        Ruta* arrayRutas = new Ruta[n];

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        for (int i = 0; i < n; i++) {
            arrayRutas[i] = actual->elemento;
            actual = actual->siguiente;
        }

        mergeSortRutas(arrayRutas, 0, n - 1);

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino
            << "] ordenadas por distancia ===" << endl;

        for (int i = 0; i < n; i++) {
            imprimirRuta(i + 1, arrayRutas[i]);
        }

        cout << "Total de rutas encontradas: " << n << endl;

        delete[] arrayRutas;
        liberarRutas(todasLasRutas);
    }

    map<Interseccion<T>*, ListaEnlazadaCalles<T>*>& getMapaGrafo() {
        return this->mapaGrafo;
    }

    void limpiarMapa() {
        for (auto elemento : this->mapaGrafo) {
            delete elemento.first;
            delete elemento.second;
        }
        this->mapaGrafo.clear();
    }

    void addCalleExistente(string id, Interseccion<T>* v1, Interseccion<T>* v2, T distancia) {
        Calle<T> calle(id, v1->getId(), v2->getId(), distancia);
        this->mapaGrafo[v1]->addLast(calle);
        this->mapaGrafo[v2]->addLast(calle);
    }
};