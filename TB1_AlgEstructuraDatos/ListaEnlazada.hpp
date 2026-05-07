#pragma once
#include <iostream>
#include "Intersecion.h"

template <typename T>
class Nodo {
public:
	Interseccion<T> valor;
	Nodo* siguiente;
	Nodo(Interseccion<T>& valor) {
		this->valor = valor;
		this->siguiente = nullptr;
	}
	Nodo(Interseccion<T>& valor, Nodo* siguiente) {
		this->valor = valor;
		this->siguiente = siguiente;
	}
};

template <typename T>
class ListaEnlazada {
private:
	Nodo<T>* head;
	int size;
	Nodo<T>* nodoEn(int pos) {
		if (pos >= this->size) {
			return nullptr;
		}
		int indice = 0;
		Nodo<T>* aux = this->head;
		while (indice < pos) {
			aux = aux->siguiente;
			indice++;
		}
		return aux;
	}
public:
	ListaEnlazada() {
		this->head = nullptr;
		this->size = 0;
	}
	~ListaEnlazada() {
		Nodo<T>* aux = this->head;
		Nodo<T>* aux2;
		while (aux != nullptr) {
			aux2 = aux->siguiente;
			delete aux;
			aux = aux2;
		}
	}
	bool estaVacio(void) {
		return this->size == 0;
	}
	void addLast(T valor) {
		Nodo<T>* nuevo = new Nodo<T>(valor);
		if (estaVacio()) this->head = nuevo;
		else {
			Nodo<T>* ultimoNodo = nodoEn(this->size - 1);
			ultimoNodo->siguiente = nuevo;
		}
		this->size++;
	}
	void imprimirElementos(void) {
		if (estaVacio()) std::cout << "No hay elementos";
		else {
			Nodo<T>* actual = this->head;
			for (int i = 0; i < this->size; i++) {
				actual->valor.imprimir();
				std::cout << " ";
				actual = actual->siguiente;
			}
		}
	}
};