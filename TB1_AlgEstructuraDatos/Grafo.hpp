#pragma once
#include <iostream>
#include <map>
#include "ListaEnlazada.hpp"
#include "Intersecion.h"
#include <cmath>
#include <vector>

template <typename T>
class Grafo {
private:
	map<Interseccion<T>*, ListaEnlazadaCalles<T>*> mapaGrafo;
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
		T trafico = rand() % 101;
		Calle<T> calle(id, vertice1->getId(), vertice2->getId(), distancia, trafico);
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
		vector<Interseccion<T>*> ints;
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
};