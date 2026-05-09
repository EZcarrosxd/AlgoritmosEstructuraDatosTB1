#pragma once
#include <iostream>
#include <map>
#include "ListaEnlazada.hpp"
#include "Intersecion.h"
#include <cmath>
#include <functional>
#include <vector>
#include <limits>

template <typename T>
class Grafo {
private:
	map<Interseccion<T>*, ListaEnlazadaCalles<T>*> mapaGrafo;
    using Ruta = pair<T, LinkedList<pair<Interseccion<T>*, Calle<T>>>>;
    void dfsRecolectar(
        Interseccion<T>* actual,
        Interseccion<T>* destino,
        map<Interseccion<T>*, bool>& visitados,
        LinkedList<pair<Interseccion<T>*, Calle<T>>>& rutaActual,
        T distanciaAcumulada,
        LinkedList<Ruta>& todasLasRutas
    ) {
        if (actual == destino) {
            todasLasRutas.push_back({ distanciaAcumulada, rutaActual });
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
                rutaActual.push_back({ vecino, calle });
                dfsRecolectar(vecino, destino, visitados, rutaActual,
                    distanciaAcumulada + calle.getDistanciaMetros(),
                    todasLasRutas);
                rutaActual.pop_back();
            }
            nodo = nodo->siguiente;
        }

        visitados[actual] = false;
    }
    void mergeSortRutas(LinkedList<Ruta>& rutas, int izq, int der) {
        if (izq >= der) return;

        int mid = izq + (der - izq) / 2;

        mergeSortRutas(rutas, izq, mid);
        mergeSortRutas(rutas, mid + 1, der);

        LinkedList<Ruta> temp;
        int i = izq, j = mid + 1;

        while (i <= mid && j <= der) {
            if (rutas[i].first <= rutas[j].first)
                temp.push_back(rutas[i++]);
            else
                temp.push_back(rutas[j++]);
        }
        while (i <= mid) temp.push_back(rutas[i++]);
        while (j <= der)  temp.push_back(rutas[j++]);

        for (int k = izq; k <= der; k++)
            rutas[k] = temp[k - izq];
    }
    void imprimirRuta(
        int numero,
        T distancia,
        const LinkedList<pair<Interseccion<T>*, Calle<T>>>& ruta
    ) {
        cout << "--- Ruta #" << numero
            << " | Distancia total: " << distancia << " m ---" << endl;
        cout << "  [" << ruta[0].first->getId() << "]";
        for (int i = 1; i < (int)ruta.size(); i++) {
            Calle<T> c = ruta[i].second;
            cout << " --[Calle " << c.getId()
                << ", dist: " << c.getDistanciaMetros() << " m]--> "
                << "[" << ruta[i].first->getId() << "]";
        }
        cout << endl << endl;
    }
    bool recolectarRutas(string idOrigen, string idDestino, LinkedList<Ruta>& todasLasRutas) {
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

        LinkedList<pair<Interseccion<T>*, Calle<T>>> rutaActual;
        rutaActual.push_back({ origen, Calle<T>() });

        dfsRecolectar(origen, destino, visitados, rutaActual, T(0), todasLasRutas);

        if (todasLasRutas.empty()) {
            cout << "No existe ninguna ruta entre los vertices indicados." << endl;
            return false;
        }

        return true;
    }
public:
	Grafo() {
	}
	~Grafo() {
		for (auto elemento : this->mapaGrafo) {
			delete elemento.first;
			delete elemento.second;
		}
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
		LinkedList<Interseccion<T>*> ints;
		for (int i = 0; i < intersecciones; i++) {
			Interseccion<int>* nuevo = new Interseccion<int>(to_string(i + 1), rand() % 100, rand() % 100);
			addInterseccion(nuevo);
			ints.push_back(nuevo);
		}
		for (int i = 0; i < calles; i++) {
			int r1, r2;
			r1 = rand() % ints.size();
			do {
				r2 = rand() % ints.size();
			} while (r1 == r2);
			addCalle(ints[r1], ints[r2]);
		}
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
        LinkedList<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino << "] ===" << endl;

        for (int i = 0; i < (int)todasLasRutas.size(); i++)
            imprimirRuta(i + 1, todasLasRutas[i].first, todasLasRutas[i].second);

        cout << "Total de rutas encontradas: " << todasLasRutas.size() << endl;
    }
    void rutaOptima(string idOrigen, string idDestino) {
        LinkedList<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        int idxOptima = 0;
        for (int i = 1; i < (int)todasLasRutas.size(); i++) {
            if (todasLasRutas[i].first < todasLasRutas[idxOptima].first)
                idxOptima = i;
        }

        cout << "=== Ruta optima de [" << idOrigen << "] a [" << idDestino << "] ===" << endl;
        imprimirRuta(1, todasLasRutas[idxOptima].first, todasLasRutas[idxOptima].second);
    }

    void rutasOrdenadasPorDistancia(string idOrigen, string idDestino) {
        LinkedList<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        mergeSortRutas(todasLasRutas, 0, todasLasRutas.size() - 1);

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino
            << "] ordenadas por distancia ===" << endl;

        for (int i = 0; i < (int)todasLasRutas.size(); i++)
            imprimirRuta(i + 1, todasLasRutas[i].first, todasLasRutas[i].second);

        cout << "Total de rutas encontradas: " << todasLasRutas.size() << endl;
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