#include "graph.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <iomanip>

//=============Clase Conexion=============//
Conexion::Conexion(Nodo* from, Nodo* to, double coste)
    : fromNodo(from), toNodo(to), coste(coste) {}

Nodo* Conexion::getFrom() const {
    return fromNodo;
}

Nodo* Conexion::getTo() const {
    return toNodo;
}

double Conexion::getCoste() const {
    return coste;
}
//________________________________________//

//=============Clase Nodo=============//
Nodo::Nodo(int identificador) : id(identificador) {}

Nodo::~Nodo() {
    for (auto conn : conexiones) {
        delete conn;
    }
}

int Nodo::getId() const {
    return id;
}

const std::vector<Conexion*>& Nodo::getConexiones() const {
    return conexiones;
}

void Nodo::addConexion(Nodo* toNodo, double coste) {
    auto it = std::find_if(conexiones.begin(), conexiones.end(),
        [toNodo](Conexion* conn) {
            return conn->getTo() == toNodo;
        });

    if (it == conexiones.end()) {
        conexiones.push_back(new Conexion(this, toNodo, coste));
    } else {
        throw std::runtime_error("La conexión ya existe entre estos nodos.");
    }
}
//____________________________________//

//=============Clase Grafo=============//
Grafo::~Grafo() {
    for (auto node : nodos) {
        delete node;
    }
}

std::vector<Conexion*> Grafo::getConexiones(Nodo* fromNodo) const {

    if( !fromNodo ) throw std::runtime_error("El nodo proporcionado es NULO.");

    return fromNodo->getConexiones();
}

Nodo* Grafo::crearNodo(int id) {
    // Verificar si un nodo con el mismo ID ya existe
    auto it = std::find_if(nodos.begin(), nodos.end(),
        [id](Nodo* nodo) {
            return nodo->getId() == id;
        });

    if (it != nodos.end()) {
        throw std::runtime_error("Un nodo con este ID ya existe.");
    }

    Nodo* nodo = new Nodo(id);
    nodos.push_back(nodo);
    return nodo;
}

// IMPLEMENTACIÓN DE getNodoById
Nodo* Grafo::getNodoById(int id) const {
    for (auto nodo : nodos) {
        if (nodo->getId() == id) {
            return nodo;
        }
    }
    return nullptr;
}

void Grafo::inicializar() {
    std::vector<std::vector<int>> mapaMatriz = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    std::vector<std::vector<Nodo*>> matrizNodos(13, std::vector<Nodo*>(11, nullptr));
    int contadorNodo = 0;

    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 11; ++j) {
            if (mapaMatriz[i][j] == 1) {
                matrizNodos[i][j] = crearNodo(contadorNodo);
                contadorNodo++;
            } else {
                matrizNodos[i][j] = nullptr;
            }
        }
    }

    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 11; ++j) {
            if( matrizNodos[i][j] != nullptr ) {
                if( i+1 < 13 && matrizNodos[i+1][j] != nullptr ) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i+1][j], 1.0);
                    matrizNodos[i+1][j]->addConexion(matrizNodos[i][j], 1.0);
                }
                if( j+1 < 11 && matrizNodos[i][j+1] != nullptr ) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i][j+1], 1.0);
                    matrizNodos[i][j+1]->addConexion(matrizNodos[i][j], 1.0);
                }
            }
        }
    }

    

    // (Opcional) Imprimir para verificar
    std::cout << "Matriz de Nodos (ID):" << std::endl;
    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 11; ++j) {
            if (matrizNodos[i][j] != nullptr) {
                std::cout << std::setw(3) << matrizNodos[i][j]->getId() << " ";
            } else {
                std::cout << std::setw(3) << -1 << " ";
            }
        }
        std::cout << std::endl;
    }

    std::cout << "\nConexiones de cada nodo:" << std::endl;
    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 11; ++j) {
            Nodo* nodo = matrizNodos[i][j];
            if (nodo != nullptr) {
                std::cout << "Nodo " << nodo->getId() << " conectado con: ";
                const auto& conexiones = nodo->getConexiones();
                for (auto& conexion : conexiones) {
                    std::cout << "(" << conexion->getTo()->getId() << ", peso=" << conexion->getCoste() << ") ";
                }
                std::cout << std::endl;
            }
        }
    }
}


