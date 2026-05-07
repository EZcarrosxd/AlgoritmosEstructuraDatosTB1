#pragma once
#include <string>


class Calificacion {
public:
    std::string idCalificacion;
    std::string idViaje;
    std::string idEmisor;
    std::string idReceptor;
    int puntajeEstrellas;
    std::string comentario;
};

class HistorialViajes {
public:
    std::string idHistorial;
    std::string idUsuario;
    int totalViajesRealizados;
    std::string fechaUltimaActualizacion;
};

class ReporteIncidente {
public:
    std::string idReporte;
    std::string idViaje;
    std::string descripcion;
    std::string gravedad; // pueden ser "Alta", "Media", "Baja" (POR AHORA SON IDEAS, SI NO LES PARECE PUEDEN CAMBIARLO)
    bool estadoResolucion;
};

class Notificacion {
public:
    std::string idNotificacion;
    std::string idDestinatario;
    std::string contenidoMensaje;
    std::string marcaTiempo;
    bool leido;
};