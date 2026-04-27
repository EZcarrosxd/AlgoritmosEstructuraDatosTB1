#pragma once
#include <iostream>
#include <map>
#include <vector>
using namespace std;

template <typename T>
class Grafo {
private:
	map<T, vector<T>> mapaGrafo;
public:
	Grafo() {
	}
	~Grafo() {
	}
	void añadirVertice(T vertice) {
		this->mapaGrafo[vertice] = {};
	}
	void añadirArista(T vertice1, T vertice2) {
		this->mapaGrafo[vertice1].push_back(vertice2);
		this->mapaGrafo[vertice2].push_back(vertice1);
	}
	void imprimirRelaciones(void) {
		for (pair<T, vector<T>> elemento : mapaGrafo) {
			cout << elemento.first << " : ";
			for (T arista : elemento.second) {
				cout << arista << " ";
			}
			cout << endl;
		}
	}
};