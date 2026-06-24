#include "Controlador.hpp"

int main() {
    srand(time(NULL));
    Controlador<int>* controlador = new Controlador<int>();
    controlador->cargarArchivos();
    int opcion;
    do {
        controlador->imprimirMenu();
        cin >> opcion;
        controlador->opciones(opcion);
    } while (opcion != 0);
    delete controlador;
    return 0;
}