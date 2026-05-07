#pragma once
#include <string>

template <typename T>
class Conductor {
private:
    std::string nombre;
    T x;
    T y;
    std::string idInterseccionActual;

public:
    Conductor(std::string nombreConductor, double posX, double posY, std::string idInterseccion) {
        this->nombre = nombreConductor;
        this->x = posX;
        this->y = posY;
        this->idInterseccionActual = idInterseccion;
    }

    std::string getNombre() { return nombre; }
    T getX() { return x; }
    T getY() { return  y; }
    std::string getIdInterseccionActual() { return idInterseccionActual; }

    void actualizarPosicion(double nuevaX, double nuevaY, std::string nuevaInterseccion) {
        x = nuevaX;
        y = nuevaY;
        idInterseccionActual = nuevaInterseccion;
    }
};
