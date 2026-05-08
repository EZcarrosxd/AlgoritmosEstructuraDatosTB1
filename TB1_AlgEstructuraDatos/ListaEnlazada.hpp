#pragma once
#include <iostream>
#include "Calle.h"

template <typename T>
class NodoCalle {
public:
	Calle<T> valor;
	NodoCalle* siguiente;
	NodoCalle(Calle<T>& valor) {
		this->valor = valor;
		this->siguiente = nullptr;
	}
	NodoCalle(Calle<T>& valor, NodoCalle* siguiente) {
		this->valor = valor;
		this->siguiente = siguiente;
	}
};

template <typename T>
class ListaEnlazadaCalles {
private:
	NodoCalle<T>* head;
	int size;
	NodoCalle<T>* nodoEn(int pos) {
		if (pos >= this->size) {
			return nullptr;
		}
		int indice = 0;
		NodoCalle<T>* aux = this->head;
		while (indice < pos) {
			aux = aux->siguiente;
			indice++;
		}
		return aux;
	}
public:
	ListaEnlazadaCalles() {
		this->head = nullptr;
		this->size = 0;
	}
	~ListaEnlazadaCalles() {
		NodoCalle<T>* aux = this->head;
		NodoCalle<T>* aux2;
		while (aux != nullptr) {
			aux2 = aux->siguiente;
			delete aux;
			aux = aux2;
		}
	}
	NodoCalle<T>* getHead(void) {
		return this->head;
	}
	bool estaVacio(void) {
		return this->size == 0;
	}
	void addLast(Calle<T> valor) {
		NodoCalle<T>* nuevo = new NodoCalle<T>(valor);
		if (estaVacio()) this->head = nuevo;
		else {
			NodoCalle<T>* ultimoNodo = nodoEn(this->size - 1);
			ultimoNodo->siguiente = nuevo;
		}
		this->size++;
	}
	void imprimirElementos(void) {
		if (estaVacio()) std::cout << "No hay calles que conecten esta interseccion" << endl;
		else {
			NodoCalle<T>* actual = this->head;
			for (int i = 0; i < this->size; i++) {
				actual->valor.imprimir();
				std::cout << endl;
				actual = actual->siguiente;
			}
		}
	}
};