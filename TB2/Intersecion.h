#pragma once
#include "Entidad.h"

template <typename T>
class Interseccion : public Entidad {
private:
    T x;
    T y;
public:
    Interseccion(string id, T x, T y) : Entidad(id) {
        this->x = x;
        this->y = y;
    }
    ~Interseccion() {
    }
    T getX() {
        return this->x;
    }
    T getY() {
        return this->y;
    }
    void imprimir() override {
        cout << "Interseccion " << this->id << " | PosX: " << this->x << " | PosY: " << this->y;
    }
};