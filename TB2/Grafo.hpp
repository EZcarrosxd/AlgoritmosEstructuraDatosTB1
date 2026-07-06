#pragma once
#include "ListaEnlazada.hpp"
#include "ListaDoble.hpp"
#include "Intersecion.h"
#include "Pila.h"
#include "ArbolBinarioBusqueda.hpp"
#include "ArbolAVL.hpp"        
#include "ArbolRojoNegro.hpp"
#include "MatrizAdyacencia.hpp"
#include "ListaAdyacencia.hpp"
#include <map>
#include <cmath>

template <typename T>
class Grafo {
private:
    map<Interseccion<T>*, ListaEnlazadaCalles<T>*> mapaGrafo;

    using Paso = pair<Interseccion<T>*, Calle<T>>;

    struct Ruta {
        T distanciaTotal;
        ListaDoble<Paso>* camino;
        Ruta() : distanciaTotal(0), camino(nullptr) {}
    };

    // Función recursiva
    void dfsRecolectar(Interseccion<T>* actual, Interseccion<T>* destino,
        map<Interseccion<T>*, bool>& visitados, Pila<pair<Interseccion<T>*, Calle<T>>>& pilaRuta,
        T distanciaAcumulada, ListaDoble<Ruta>& todasLasRutas) {
        if (actual == destino) {
            Ruta nuevaRuta;
            nuevaRuta.distanciaTotal = distanciaAcumulada;
            nuevaRuta.camino = new ListaDoble<Paso>();

            vector<Paso> rutaOrdenada = pilaRuta.copiarAVector();
            for (auto& paso : rutaOrdenada)
                nuevaRuta.camino->insertarFinal(paso);

            todasLasRutas.insertarFinal(nuevaRuta);
            return;
        }

        visitados[actual] = true;

        NodoCalle<T>* nodo = this->mapaGrafo[actual]->getHead();
        while (nodo != nullptr) {
            Calle<T>& calle = nodo->valor;

            string idVecino = (calle.getIdInterseccionOrigen() == actual->getId())
                ? calle.getIdInterseccionDestino()
                : calle.getIdInterseccionOrigen();

            Interseccion<T>* vecino = buscarInterseccion(idVecino);

            if (vecino != nullptr && !visitados[vecino]) {
                pilaRuta.apilar({ vecino, calle });

                // Llamada recursiva a la función para acumular las distancias
                dfsRecolectar(vecino, destino, visitados, pilaRuta,
                    distanciaAcumulada + calle.getDistanciaMetros(),
                    todasLasRutas);

                pilaRuta.desapilar();
            }
            nodo = nodo->siguiente;
        }

        visitados[actual] = false;
    }

    bool recolectarRutas(string idOrigen, string idDestino, ListaDoble<Ruta>& todasLasRutas) {
        Interseccion<T>* origen = buscarInterseccion(idOrigen);
        Interseccion<T>* destino = buscarInterseccion(idDestino);

        if (origen == nullptr) {
            cout << "Interseccion origen '" << idOrigen << "' no encontrada." << endl;
            return false;
        }
        if (destino == nullptr) {
            cout << "Interseccion destino '" << idDestino << "' no encontrada." << endl;
            return false;
        }
        if (origen == destino) {
            cout << "Origen y destino son el mismo vertice." << endl;
            return false;
        }

        map<Interseccion<T>*, bool> visitados;
        for (auto& par : this->mapaGrafo)
            visitados[par.first] = false;

        Pila<pair<Interseccion<T>*, Calle<T>>> pilaRuta;
        pilaRuta.apilar({ origen, Calle<T>() });

        dfsRecolectar(origen, destino, visitados, pilaRuta, T(0), todasLasRutas);

        if (todasLasRutas.getCantidad() == 0) {
            cout << "No existe ninguna ruta entre los vertices indicados." << endl;
            return false;
        }
        return true;
    }
    void imprimirRuta(int numero, Ruta& ruta) {
        cout << "--- Ruta #" << numero
            << " | Distancia total: " << ruta.distanciaTotal << " m ---" << endl;

        Nodo<Paso>* actual = ruta.camino->getInicio();

        // Lambda 11: Imprimir calle
        auto imprimirCalle = [](string id, T dist, string id2) {
            cout << " --[Calle " << id << ", dist: " << dist << " m]--> " << "[" << id2 << "]";
            };

        if (actual != nullptr) {
            cout << "  [" << actual->elemento.first->getId() << "]";
            actual = actual->siguiente;

            while (actual != nullptr) {
                Calle<T> c = actual->elemento.second;
                imprimirCalle(c.getId(), c.getDistanciaMetros(), actual->elemento.first->getId());
                actual = actual->siguiente;
            }
        }
        cout << endl << endl;
    }

    void liberarRutas(ListaDoble<Ruta>& rutas) {
        Nodo<Ruta>* aux = rutas.getInicio();
        while (aux != nullptr) {
            delete aux->elemento.camino;
            aux = aux->siguiente;
        }
    }

public:
    Grafo() {}

    ~Grafo() {
        limpiarMapa();
    }

    void addInterseccion(Interseccion<T>* nuevo) {
        this->mapaGrafo[nuevo] = new ListaEnlazadaCalles<T>();
    }

    void addCalle(Interseccion<T>* vertice1, Interseccion<T>* vertice2) {
        string id = to_string(1 + rand() % 201);
        T distancia = sqrt(pow((vertice1->getX() - vertice2->getX()), 2) + pow((vertice1->getY() - vertice2->getY()), 2));
        Calle<T> calle(id, vertice1->getId(), vertice2->getId(), distancia);
        this->mapaGrafo[vertice1]->addLast(calle);
        this->mapaGrafo[vertice2]->addLast(calle);
    }

    void imprimirRelaciones(void) {
        for (auto elemento : this->mapaGrafo) {
            elemento.first->imprimir();
            cout << ": " << endl;
            elemento.second->imprimirElementos();
            cout << endl;
        }
    }

    // Construye la matriz de adyacencia a partir del grafo y la imprime.
    // Cada calle conecta dos intersecciones de forma bidireccional.
    void imprimirMatrizAdyacencia(void) {
        if (this->mapaGrafo.empty()) {
            cout << "El mapa esta vacio. Genere un mapa primero." << endl;
            return;
        }

        // 1) Recolectar los nombres (ids) de todas las intersecciones
        vector<string> nombres;
        for (auto elemento : this->mapaGrafo) {
            nombres.push_back(elemento.first->getId());
        }

        // 2) Crear la matriz de adyacencia con esos nodos
        MatrizAdyacencia matriz(nombres);

        // 3) Recorrer las calles de cada interseccion y marcar las conexiones
        for (auto elemento : this->mapaGrafo) {
            ListaEnlazadaCalles<T>* calles = elemento.second;
            NodoCalle<T>* actual = calles->getHead();
            while (actual != nullptr) {
                string origen = actual->valor.getIdInterseccionOrigen();
                string destino = actual->valor.getIdInterseccionDestino();
                matriz.agregarConexion(origen, destino); // bidireccional
                actual = actual->siguiente;
            }
        }
        matriz.Imprimir();
    }

    // Construye la lista de adyacencia a partir del grafo y la imprime.
    // Cada calle conecta dos intersecciones de forma bidireccional.
    void imprimirListaAdyacencia(void) {
        if (this->mapaGrafo.empty()) {
            cout << "El mapa esta vacio. Genere un mapa primero." << endl;
            return;
        }

        // 1) Recolectar los nombres (ids) de todas las intersecciones
        vector<string> nombres;
        for (auto elemento : this->mapaGrafo) {
            nombres.push_back(elemento.first->getId());
        }

        // 2) Crear la lista de adyacencia con esos nodos
        ListaAdyacencia lista(nombres);

        // 3) Recorrer las calles de cada interseccion y conectar los nodos.
        // Cada calle aparece en la lista de sus dos intersecciones (origen y destino),
        // por lo que se lleva un registro de las calles ya procesadas para no
        // duplicar la arista en la lista de adyacencia.
        map<string, bool> calleProcesada;
        for (auto elemento : this->mapaGrafo) {
            ListaEnlazadaCalles<T>* calles = elemento.second;
            NodoCalle<T>* actual = calles->getHead();
            while (actual != nullptr) {
                string idCalle = actual->valor.getId();
                if (!calleProcesada[idCalle]) {
                    string origen = actual->valor.getIdInterseccionOrigen();
                    string destino = actual->valor.getIdInterseccionDestino();
                    lista.agregarArista(origen, destino); // bidireccional
                    calleProcesada[idCalle] = true;
                }
                actual = actual->siguiente;
            }
        }
        lista.Imprimir();
    }

    void generarMapa(int intersecciones, int calles) {
        this->limpiarMapa();
        ListaDoble<Interseccion<T>*> listaInts;

        for (int i = 0; i < intersecciones; i++) {
            Interseccion<T>* nuevo = new Interseccion<int>(to_string(i + 1), rand() % 100, rand() % 100);
            addInterseccion(nuevo);
            listaInts.insertarFinal(nuevo);
        }

        for (int i = 0; i < calles; i++) {
            int r1 = rand() % intersecciones;
            int r2;
            do { r2 = rand() % intersecciones; } while (r1 == r2);
            addCalle(listaInts.obtenerElementoEn(r1), listaInts.obtenerElementoEn(r2));
            _sleep(5);
        }
    }

    Interseccion<T>* buscarInterseccion(string id) {
        for (auto elemento : this->mapaGrafo) {
            if (elemento.first->getId() == id) {
                return elemento.first;
            }
        }
        return nullptr;
    }

    void imprimirRutas(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino << "] ===" << endl;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        int i = 1;
        while (actual != nullptr) {
            imprimirRuta(i++, actual->elemento);
            actual = actual->siguiente;
        }

        cout << "Total de rutas encontradas: " << todasLasRutas.getCantidad() << endl;
        liberarRutas(todasLasRutas);
    }

    void rutaOptima(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;

        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        Ruta* optima = &(actual->elemento);

        while (actual != nullptr) {
            if (actual->elemento.distanciaTotal < optima->distanciaTotal) {
                optima = &(actual->elemento);
            }
            actual = actual->siguiente;
        }

        cout << "=== Ruta optima de [" << idOrigen << "] a [" << idDestino << "] ===" << endl;
        imprimirRuta(0, *optima);

        liberarRutas(todasLasRutas);
    }

    void rutasOrdenadasPorDistancia(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;
        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        // Lambda 12: Ordenar rutas por distancia (MergeSort)
        todasLasRutas.ordenar([](Ruta a, Ruta b) {
            return a.distanciaTotal <= b.distanciaTotal;
            });

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino
            << "] ordenadas por distancia (Sin arreglos temporales) ===" << endl;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        int i = 1;
        while (actual != nullptr) {
            imprimirRuta(i++, actual->elemento);
            actual = actual->siguiente;
        }

        cout << "Total de rutas encontradas: " << todasLasRutas.getCantidad() << endl;
        liberarRutas(todasLasRutas);
    }

    // Igual que rutasOrdenadasPorDistancia, pero utilizando el algoritmo Shell Sort
    // para ordenar las rutas encontradas segun su distancia total.
    void rutasOrdenadasPorDistanciaShellSort(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;
        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        // Lambda 13: Ordenar rutas por distancia (ShellSort)
        todasLasRutas.ordenarShellSort([](Ruta a, Ruta b) {
            return a.distanciaTotal <= b.distanciaTotal;
            });

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino
            << "] ordenadas por distancia (Shell Sort) ===" << endl;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        int i = 1;
        while (actual != nullptr) {
            imprimirRuta(i++, actual->elemento);
            actual = actual->siguiente;
        }

        cout << "Total de rutas encontradas: " << todasLasRutas.getCantidad() << endl;
        liberarRutas(todasLasRutas);
    }

    // Igual que rutasOrdenadasPorDistancia, pero utilizando el algoritmo Quick Sort
    // (ya implementado en ListaDoble) para ordenar las rutas encontradas segun su distancia total.
    void rutasOrdenadasPorDistanciaQuickSort(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;
        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        // Lambda 14: Ordenar rutas por distancia (QuickSort)
        todasLasRutas.ordenarQuickSort([](Ruta a, Ruta b) {
            return a.distanciaTotal <= b.distanciaTotal;
            });

        cout << "=== Rutas de [" << idOrigen << "] a [" << idDestino
            << "] ordenadas por distancia (Quick Sort) ===" << endl;

        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        int i = 1;
        while (actual != nullptr) {
            imprimirRuta(i++, actual->elemento);
            actual = actual->siguiente;
        }

        cout << "Total de rutas encontradas: " << todasLasRutas.getCantidad() << endl;
        liberarRutas(todasLasRutas);
    }

    map<Interseccion<T>*, ListaEnlazadaCalles<T>*>& getMapaGrafo() {
        return this->mapaGrafo;
    }

    // Almacena las distancias de todas las rutas en el ABB original,
    // en un Árbol AVL y en un Árbol Rojo-Negro para comparar su comportamiento in-order.
    void distanciasEnArbol(string idOrigen, string idDestino) {
        ListaDoble<Ruta> todasLasRutas;
        if (!recolectarRutas(idOrigen, idDestino, todasLasRutas)) return;

        // Mantenemos intacto el modelo de árbol original
        ArbolBinario<T> arbolDistancias;
        // Añadimos las dos implementaciones balanceadas
        ArbolAVL<T> arbolAVL;
        ArbolRojoNegro<T> arbolRojoNegro;

        int total = 0;
        Nodo<Ruta>* actual = todasLasRutas.getInicio();
        while (actual != nullptr) {
            // Inserción en paralelo en las 3 estructuras de datos
            arbolDistancias.insertarValor(actual->elemento.distanciaTotal);
            arbolAVL.insertarValor(actual->elemento.distanciaTotal);
            arbolRojoNegro.insertarValor(actual->elemento.distanciaTotal);

            total++;
            actual = actual->siguiente;
        }

        cout << "=== DISTANCIAS DE RUTAS ALMACENADAS EN LOS TRES ÁRBOLES ===" << endl;

        // 1. Mostrar Árbol Binario original
        cout << "\n[1] Arbol Binario de Busqueda Original (In-Orden):" << endl;
        arbolDistancias.imprimirInOrden();
        cout << endl;

        // 2. Mostrar Árbol AVL
        cout << "\n[2] Arbol AVL (In-Orden):" << endl;
        arbolAVL.imprimirInOrden();
        cout << endl;

        // 3. Mostrar Árbol Rojo-Negro
        cout << "\n[3] Arbol Rojo-Negro Balanceado (In-Orden):" << endl;
        arbolRojoNegro.imprimirInOrden();
        cout << endl;

        cout << "\nTotal de rutas procesadas en los arboles: " << total << endl;

        liberarRutas(todasLasRutas);
    }

    void limpiarMapa() {
        for (auto elemento : this->mapaGrafo) {
            delete elemento.first;
            delete elemento.second;
        }
        this->mapaGrafo.clear();
    }

    void addCalleExistente(string id, Interseccion<T>* v1, Interseccion<T>* v2, T distancia) {
        Calle<T> calle(id, v1->getId(), v2->getId(), distancia);
        this->mapaGrafo[v1]->addLast(calle);
        this->mapaGrafo[v2]->addLast(calle);
    }
};