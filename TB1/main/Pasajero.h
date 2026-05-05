#pragma once
#include <string>

class Pasajero {
private:
    std::string nombre;
    double x; 
    double y; 

public:
    
    Pasajero(std::string nombrePasajero, double posX, double posY) {
        nombre = nombrePasajero;
        x = posX;
        y = posY;
    }

    
    std::string getNombre() { return nombre; }
    double getX() { return x; }
    double getY() { return y; }

    void actualizarPosicion(double nuevaX, double nuevaY) {
        x = nuevaX;
        y = nuevaY;
    }
};