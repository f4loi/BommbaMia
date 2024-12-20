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

Nodo::Nodo(int id, int posX, int posY) : id(id), posX(posX), posY(posY) {}

Nodo::~Nodo() {
    for (auto conn : conexiones) {
        delete conn;
    }
}

int Nodo::getId() const {
    return id;
}

int Nodo::getPosX() const {
    return posX;
}

int Nodo::getPosY() const {
    return posY;
}

// void Nodo::addConexion(Nodo* toNode, double cost) {
//     conexiones.push_back(new Conexion(this, toNode, cost));
// }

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

Nodo* Grafo::crearNodo(int id, int posX, int posY) {
    // std::cout<<"Crear NODO\n";
    // Verificar si un nodo con el mismo ID ya existe
    auto it = std::find_if(nodos.begin(), nodos.end(),
        [id](Nodo* nodo) {
            return nodo->getId() == id;
        });

    if (it != nodos.end()) {
        throw std::runtime_error("Un nodo con este ID ya existe.");
    }

    // Crear el nodo con id, posX y posY
    Nodo* nodo = new Nodo(id, posX, posY);
    nodos.push_back(nodo);
    return nodo;
}

Nodo* Grafo::getNodoById(int id) const {
    for (auto nodo : nodos) {
        if (nodo->getId() == id) {
            return nodo;
        }
    }
    return nullptr;
}

Nodo* Grafo::getNodoByPos(int getX, int getY) const {
    for (auto nodo : nodos) {
        if ( nodo->getPosX() == getX ) {
            if ( nodo->getPosY() == getY ) {
                return nodo;
            }
        }
    }
    return nullptr;
}

void Grafo::inicializar() {
    std::vector<std::vector<int>> mapaMatriz = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    int fil = mapaMatriz.size();
    int col = mapaMatriz[0].size();
    
    std::vector<std::vector<Nodo*>> matrizNodos(fil, std::vector<Nodo*>(col, nullptr));
    int contadorNodo = 0;
    
    for (int i = 0; i < fil; ++i) {
        for (int j = 0; j < col; ++j) {
            if (mapaMatriz[i][j] == 1) {
                matrizNodos[i][j] = crearNodo(contadorNodo, i, j);
                contadorNodo++;
            }
        }
    }

    std::cout<<"[Nodos creados] \n";

    for (int i = 0; i < fil; ++i) {
        for (int j = 0; j < col; ++j) {
            if (matrizNodos[i][j] != nullptr) {
                if (i > 0 && matrizNodos[i-1][j] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i-1][j], 1.0);
                }
                if (i < 10 && matrizNodos[i+1][j] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i+1][j], 1.0);
                }
                if (j > 0 && matrizNodos[i][j-1] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i][j-1], 1.0);
                }
                if (j < 12 && matrizNodos[i][j+1] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i][j+1], 1.0);
                }
            }
        }
    }
    std::cout<<"[Conexiones creadas]\n";

    // (Opcional) Imprimir para verificar
    std::cout << "Matriz de Nodos (ID):" << std::endl;
    for (int i = 0; i < fil; ++i) {
        for (int j = 0; j < col; ++j) {
            if (matrizNodos[i][j] != nullptr) {
                std::cout << std::setw(3) << matrizNodos[i][j]->getId() << " ";
            } else {
                std::cout << std::setw(3) << -1 << " ";
            }
        }
        std::cout << std::endl;
    }

    // std::cout << "\nConexiones de cada nodo:" << std::endl;
    // for (int i = 0; i < fil; ++i) {
    //     for (int j = 0; j < col; ++j) {
    //         Nodo* nodo = matrizNodos[i][j];
    //         if (nodo != nullptr) {
    //             std::cout << "Nodo " << nodo->getId() << " conectado con: ";
    //             const auto& conexiones = nodo->getConexiones();
    //             for (auto& conexion : conexiones) {
    //                 std::cout << "(" << conexion->getTo()->getId() << ", peso=" << conexion->getCoste() << ") ";
    //             }
    //             std::cout << std::endl;
    //         }
    //     }
    // }
}


