#pragma once
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

class MatrizAdyacencia {
private:
    vector<string> nombres; // Nombre de los nodos
    // Matriz Adyacencia, vector de vectores de enteros (0 o 1)
    vector<vector<int>> mat;

    // Devuelve la posicion de un nodo por su nombre (-1 si no existe)
    int indiceDe(const string& nombre) {
        for (int i = 0; i < (int)nombres.size(); i++) {
            if (nombres[i] == nombre) return i;
        }
        return -1;
    }
public:
    MatrizAdyacencia(vector<string>& nodos) {
        int cantidad = nodos.size();
        for (int i = 0; i < cantidad; i++) {
            nombres.push_back(nodos[i]);
        }
        // Al construir generamos una matriz de 0s.
        for (int i = 0; i < cantidad; i++) {
            vector<int> fila(cantidad, 0);
            mat.push_back(fila);
        }
    }

    // Registra una conexion entre dos intersecciones.
    // Como las calles son bidireccionales, marca [a][b] y [b][a].
    void agregarConexion(const string& origen, const string& destino) {
        int i = indiceDe(origen);
        int j = indiceDe(destino);
        if (i == -1 || j == -1) return; // alguno no existe
        mat[i][j] = 1;
        mat[j][i] = 1; // bidireccional
    }

    void Imprimir() {
        int cantidad = nombres.size();

        // Calcular el ancho de columna segun el nombre mas largo (minimo 2)
        int ancho = 2;
        for (int i = 0; i < cantidad; i++) {
            if ((int)nombres[i].size() > ancho) ancho = nombres[i].size();
        }

        // Cabecera con los nombres de las columnas
        cout << setw(ancho) << " " << " ";
        for (int i = 0; i < cantidad; i++) {
            cout << setw(ancho) << nombres[i] << " ";
        }
        cout << endl;

        // Filas: nombre de la fila + valores alineados bajo cada columna
        for (int i = 0; i < cantidad; i++) {
            cout << setw(ancho) << nombres[i] << " ";
            for (int j = 0; j < cantidad; j++) {
                cout << setw(ancho) << mat[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
};