#pragma once
#include <iostream>
#include <map>
#include "ListaEnlazada.hpp"
#include "Intersecion.h"

template <typename T>
class Grafo {
private:
	map<Interseccion<T>*, ListaEnlazada<T>*> mapaGrafo;
public:
	Grafo() {
	}
	~Grafo() {
	}
	void addInterseccion(string id, T x, T y) {
		Interseccion<T>* nuevo = new Interseccion<T>(id, x, y);
		this->mapaGrafo[nuevo] = new ListaEnlazada<T>();
	}
	void añadirArista(Interseccion<T> vertice1, Interseccion<T> vertice2) {
		this->mapaGrafo[vertice1]->addLast(vertice2);
		this->mapaGrafo[vertice2]->addLast(vertice1);
	}
	void imprimirRelaciones(void) {
		for (auto elemento : mapaGrafo) {
			elemento.first->imprimir();
			cout << " : ";
			elemento.second->imprimirElementos();
			cout << endl;
		}
	}
};