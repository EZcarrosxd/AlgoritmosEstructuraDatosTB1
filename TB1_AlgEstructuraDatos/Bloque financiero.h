#pragma once
#include <string>

class Tarifa {
public:
    std::string idTarifa;
    double montoBase;
    double costoPorKilometro;
    double factorMultiplicadorDinamico;
};

class Factura {
public:
    std::string idFactura;
    std::string idViaje;
    double montoTotal;
    std::string fechaEmision;
    double impuestoAplicado;
};

class MetodoPago {
public:
    std::string idMetodo;
    std::string tipo; // Tarjeta_Credito, "Efectivo",  o Billetera_Digital
    std::string proveedor;
    bool estadoVerificacion;
};

class CuponDescuento {
public:
    std::string codigoCupon;
    double porcentajeDescuento;
    double montoMaximoDescuento;
    std::string fechaExpiracion;
};