#pragma once
#include <iostream>
#include <functional>

template <typename T>
class Nodo {
public:
    T elemento;
    Nodo<T>* siguiente;
    Nodo<T>* anterior;
    Nodo(T v) : elemento(v), siguiente(nullptr), anterior(nullptr) {}
};

template <typename T>
class ListaDoble {
private:
    Nodo<T>* inicio;
    Nodo<T>* fin;
    int cantidad;

public:

    class Iterador {
        Nodo<T>* actual;
    public:
        Iterador(Nodo<T>* nodo) : actual(nodo) {}
        bool operator!=(const Iterador& otro) const { return actual != otro.actual; }
        T operator*() { return actual->elemento; }
        Iterador& operator++() {
            if (actual) actual = actual->siguiente;
            return *this;
        }
    };

    Iterador begin() { return Iterador(inicio); }
    Iterador end() { return Iterador(nullptr); }

    ListaDoble() : inicio(nullptr), fin(nullptr), cantidad(0) {}

    ~ListaDoble() {
        while (this->inicio != nullptr) {
            eliminarInicio();
        }
    }

    void ordenarQuickSort(std::function<bool(T, T)> comparador) {
        if (this->inicio != nullptr && this->inicio != this->fin) {
            quickSortRecursivo(this->inicio, this->fin, comparador);
        }
    }

    // Algoritmo Shell Sort adaptado a una lista doblemente enlazada.
    void ordenarShellSort(std::function<bool(T, T)> comparador) {
        if (this->cantidad <= 1) return;

        for (int gap = this->cantidad / 2; gap > 0; gap /= 2) {
            // Recorremos la lista comenzando desde el nodo ubicado en la posicion "gap"
            Nodo<T>* i = obtenerNodoEn(gap);

            while (i != nullptr) {
                Nodo<T>* siguienteIteracion = i->siguiente;
                Nodo<T>* j = i;
                Nodo<T>* jMenosGap = retrocederNodo(j, gap);
                T temp = j->elemento;

                // Insercion
                while (jMenosGap != nullptr && comparador(temp, jMenosGap->elemento)) {
                    j->elemento = jMenosGap->elemento;
                    j = jMenosGap;
                    jMenosGap = retrocederNodo(j, gap);
                }
                j->elemento = temp;

                i = siguienteIteracion;
            }
        }
    }

    bool estaVacio(void) { return this->cantidad == 0; }

    void insertarFinal(T v) {
        Nodo<T>* nuevo = new Nodo<T>(v);
        if (this->estaVacio()) {
            this->inicio = this->fin = nuevo;
        }
        else {
            this->fin->siguiente = nuevo;
            nuevo->anterior = this->fin;
            this->fin = nuevo;
        }
        this->cantidad++;
    }


    void eliminarInicio() {
        if (!this->estaVacio()) {
            Nodo<T>* temp = this->inicio;
            this->inicio = this->inicio->siguiente;
            if (this->inicio != nullptr) {
                this->inicio->anterior = nullptr;
            }
            else {
                this->fin = nullptr;
            }
            delete temp;
            this->cantidad--;
        }
    }


    T* buscar(std::function<bool(T)> criterio) {
        Nodo<T>* aux = inicio;
        while (aux != nullptr) {
            if (criterio(aux->elemento)) {
                return &(aux->elemento);
            }
            aux = aux->siguiente;
        }
        return nullptr;
    }

    // Función recursiva
    void mostrarRecursivo(Nodo<T>* actual) {
        if (actual == nullptr) {
            std::cout << "nullptr" << std::endl;
            return;
        }
        std::cout << actual->elemento << " <-> ";
        mostrarRecursivo(actual->siguiente);
    }

    T obtenerElementoEn(int pos) {
        Nodo<T>* aux = inicio;
        int i = 0;
        while (aux != nullptr && i < pos) {
            aux = aux->siguiente;
            i++;
        }
        if (aux == nullptr) throw std::out_of_range("Indice fuera de rango");
        return aux->elemento;
    }

    void eliminarFinal() {
        if (!this->estaVacio()) {
            Nodo<T>* temp = this->fin;
            this->fin = this->fin->anterior;
            if (this->fin != nullptr) {
                this->fin->siguiente = nullptr;
            }
            else {
                this->inicio = nullptr;
            }
            delete temp;
            this->cantidad--;
        }
    }

    void ordenar(std::function<bool(T, T)> comparador) {
        if (this->cantidad <= 1) return;
        this->inicio = mergeSortRec(this->inicio, comparador);

        Nodo<T>* aux = this->inicio;
        this->inicio->anterior = nullptr;
        while (aux->siguiente != nullptr) {
            aux->siguiente->anterior = aux;
            aux = aux->siguiente;
        }
        this->fin = aux;
    }

    Nodo<T>* getInicio() { return inicio; }
    int getCantidad() { return cantidad; }

    void recorrer(std::function<void(T)> accion) {
        Nodo<T>* actual = this->inicio;
        while (actual != nullptr) {
            accion(actual->elemento);
            actual = actual->siguiente;
        }
    }

    void limpiar() {
        while (this->inicio != nullptr) {
            Nodo<T>* temp = this->inicio;
            this->inicio = this->inicio->siguiente;
            delete temp;
        }
        this->inicio = this->fin = nullptr;
        this->cantidad = 0;
    }
private:
    // Función recursiva Ordenamiento MergeSort
    Nodo<T>* mergeSortRec(Nodo<T>* head, std::function<bool(T, T)> comp) {
        if (!head || !head->siguiente) return head;

        Nodo<T>* middle = obtenerMitad(head);
        Nodo<T>* nextToMiddle = middle->siguiente;
        middle->siguiente = nullptr;

        // Llamada recursiva para cada mitad
        Nodo<T>* left = mergeSortRec(head, comp);
        Nodo<T>* right = mergeSortRec(nextToMiddle, comp);

        return mezclar(left, right, comp);
    }

    Nodo<T>* obtenerMitad(Nodo<T>* head) {
        Nodo<T>* slow = head;
        Nodo<T>* fast = head->siguiente;
        while (fast != nullptr && fast->siguiente != nullptr) {
            slow = slow->siguiente;
            fast = fast->siguiente->siguiente;
        }
        return slow;
    }

    // Función recursiva
    Nodo<T>* mezclar(Nodo<T>* a, Nodo<T>* b, std::function<bool(T, T)> comp) {
        if (!a) return b;
        if (!b) return a;

        Nodo<T>* result = nullptr;
        // Llamada recursiva para juntar los nodos
        if (comp(a->elemento, b->elemento)) {
            result = a;
            result->siguiente = mezclar(a->siguiente, b, comp);
        }
        else {
            result = b;
            result->siguiente = mezclar(a, b->siguiente, comp);
        }
        return result;
    }

    // Devuelve el nodo ubicado en la posicion "pos" (0-indexado) o nullptr si no existe.
    Nodo<T>* obtenerNodoEn(int pos) {
        Nodo<T>* aux = this->inicio;
        int i = 0;
        while (aux != nullptr && i < pos) {
            aux = aux->siguiente;
            i++;
        }
        return aux;
    }

    // Retrocede "pasos" nodos desde "nodo" utilizando el puntero "anterior".
    Nodo<T>* retrocederNodo(Nodo<T>* nodo, int pasos) {
        Nodo<T>* aux = nodo;
        for (int i = 0; i < pasos && aux != nullptr; i++) {
            aux = aux->anterior;
        }
        return aux;
    }

    Nodo<T>* particion(Nodo<T>* bajo, Nodo<T>* alto, std::function<bool(T, T)> comparador) {
        T pivote = alto->elemento;
        Nodo<T>* i = bajo->anterior;

        for (Nodo<T>* j = bajo; j != alto; j = j->siguiente) {
            if (comparador(j->elemento, pivote)) {
                i = (i == nullptr) ? bajo : i->siguiente;
                std::swap(i->elemento, j->elemento);
            }
        }
        i = (i == nullptr) ? bajo : i->siguiente;
        std::swap(i->elemento, alto->elemento);
        return i;
    }

    // Ordenamiento Quick Sort
    void quickSortRecursivo(Nodo<T>* bajo, Nodo<T>* alto, std::function<bool(T, T)> comparador) {
        if (alto != nullptr && bajo != alto && bajo != alto->siguiente) {
            Nodo<T>* p = particion(bajo, alto, comparador);
            quickSortRecursivo(bajo, p->anterior, comparador);
            quickSortRecursivo(p->siguiente, alto, comparador);
        }
    }
};