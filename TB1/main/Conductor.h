#pragma once
#include <string>

class Conductor {
private:
    std::string nombre;
    double x; 
    double y; 

public:
    
    Conductor(std::string nombreConductor, double posX, double posY) {
        nombre = nombreConductor;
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