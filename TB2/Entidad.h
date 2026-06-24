#pragma once
#include <string>
#include <iostream>
using namespace std;

class Entidad {
protected:
    string id;
public:
    Entidad() {
        this->id = "";
    }
    Entidad(string id) {
        this->id = id;
    }
    ~Entidad() {
    }
    string getId() {
        return this->id;
    }
    virtual void imprimir() = 0;
};