#include "iostream"
#include "Grafo.hpp"

int main() {

	Grafo<int>* grafo = new Grafo<int>();
	grafo->añadirVertice(2);
	grafo->añadirVertice(4);
	grafo->añadirVertice(10);
	grafo->añadirArista(2, 4);
	grafo->añadirArista(10, 4);
	grafo->añadirArista(2, 10);
	grafo->imprimirRelaciones();
	cout << "Probando, probando" << endl;
	delete grafo;
	return 0;
}