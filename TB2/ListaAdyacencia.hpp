#pragma once
#include <iostream>
#include <vector>
using namespace std;

constexpr int NODE_NOT_FOUND = -1;

class ListaAdyacencia {
private:
    vector<string> nombres; // Nombre de los nodos
    vector<vector<int>> adj; // vector para cada nodo
public:
    ListaAdyacencia(vector<string>& nodos) {
        int cantidad = nodos.size();
        for (int i = 0; i < cantidad; i++) {
            nombres.push_back(nodos[i]);
        }
        // Al construir generamos un vector vacío para cada nodo
        for (int i = 0; i < cantidad; i++) {
            adj.push_back({});
        }
    }

    int obtenerIndice(const string& nodo) {
        for (int i = 0; i < nombres.size(); i++) {
            if (nombres[i] == nodo)
                return i; // Ubicamos el índice
        }
        // Si no existe entonces retornamos -1
        return NODE_NOT_FOUND;
    }

    // Arista que une a -> b, b -> a
    void agregarArista(const string& a, const string& b) {
        int indice_a = obtenerIndice(a);
        int indice_b = obtenerIndice(b);
        if (indice_a == NODE_NOT_FOUND || indice_b == NODE_NOT_FOUND) {
            cout << "ERROR: Ambos nodos deben existir";
            return;
        }
        // Estamos creando la arista entre el nodo a y b
        adj[indice_a].push_back(indice_b);
        adj[indice_b].push_back(indice_a); // Grafo no dirigido
    }

    void Imprimir() {
        int cantidad = nombres.size();
        for (int i = 0; i < cantidad; i++) {
            cout << nombres[i] << " -> ";
            // adj[i] -> vector de nodos que están relacionados con el nodo original
            // en otras palabras sus conexiones o aristas
            int cantidad_nodos = adj[i].size();
            if (cantidad_nodos == 0)
                cout << "Vacio";
            else {
                for (int j = 0; j < cantidad_nodos; j++) {
                    int indice_nodo = adj[i][j];
                    cout << nombres[indice_nodo] << " ";
                }
            }
            cout << endl;
        }
        cout << endl;
    }
};