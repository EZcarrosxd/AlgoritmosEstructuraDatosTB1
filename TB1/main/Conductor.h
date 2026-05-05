#pragma once
#include <string>

class Conductor {
private:
    std::string nombre;
    double x;
    double y;
    std::string idInterseccionActual;

public:
    Conductor(std::string nombreConductor, double posX, double posY, std::string idInterseccion) {
        nombre = nombreConductor;
        x = posX;
        y = posY;
        idInterseccionActual = idInterseccion;
    }

    std::string getNombre() { return nombre; }
    double getX() { return x; }
    double getY() { return  y; }
    std::string getIdInterseccionActual() { return idInterseccionActual; }

    void actualizarPosicion(double nuevaX, double nuevaY, std::string nuevaInterseccion) {
        x = nuevaX;
        y = nuevaY;
        idInterseccionActual = nuevaInterseccion;
    }
};
