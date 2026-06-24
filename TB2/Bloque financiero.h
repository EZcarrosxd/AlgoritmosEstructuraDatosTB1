#pragma once
#include <string>

class EstructuraCostos {
public:
    std::string idConfiguracion;
    double montoBase;
    double costoPorKilometro;
    double factorMultiplicadorDinamico;

    std::string codigoCupon;
    double porcentajeDescuento;
    double montoMaximoDescuento;
    std::string fechaExpiracionCupon;

    EstructuraCostos() : montoBase(0), costoPorKilometro(0), factorMultiplicadorDinamico(1.0),
        porcentajeDescuento(0), montoMaximoDescuento(0) {
    }
};

class ComprobantePago {
public:
    std::string idFactura;
    std::string idViaje;
    double montoTotal;
    std::string fechaEmision;
    double impuestoAplicado;

    std::string idMetodo;
    std::string tipoMetodo;
    std::string proveedor;
    bool estadoVerificacion;

    ComprobantePago() : montoTotal(0), impuestoAplicado(0), estadoVerificacion(false) {}
};