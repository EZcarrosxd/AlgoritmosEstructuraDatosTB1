#pragma once
#include <string>
using namespace std;

template <typename T>
class Interseccion {
private:
    string id;
    T x;
    T y;
public:
    Interseccion(string id, T x, T y) {
        this->id = id;
        this->x = x;
        this->y = y;
    }
    ~Interseccion() {
    }
    string getId() {
        return this->id;
    }
    T getX() {
        return this->x:
    }
    T getY() {
        return this->y;
    }
    void imprimir() {
        cout << "Interseccion " << this->id << " | PosX: " << this->x << " | PosY: " << this->y;
    }
};