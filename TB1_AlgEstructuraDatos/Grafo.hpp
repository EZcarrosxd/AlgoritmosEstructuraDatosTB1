#pragma once
#include <iostream>
#include <map>
#include "ListaEnlazada.hpp"
#include "Intersecion.h"
#include <cmath>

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
		T distancia = sqrt(pow((vertice1->getX() - vertice2->getX()), 2) - pow((vertice1->getY() - vertice2->getY()), 2));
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
};