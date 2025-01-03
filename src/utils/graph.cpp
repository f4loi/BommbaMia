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

void Grafo::inicializar(const std::vector<std::vector<int>> mapaMatriz) {
    // Queremos 13 filas (i = 0..12) y 15 columnas (j = 0..14)
    // con el patrón de Bomberman:
    //  1) Bordes = 1 (bloque irrompible)
    //  2) Interior: celdas pares (i%2==0 && j%2==0) => 1
    //  3) Resto => 0
    // Posteriormente, crearemos nodos sólo en las celdas == 0 (espacios).

    int cols  = 15;
    int filas = 13;

    // std::vector<std::vector<int>> mapaMatriz(filas, std::vector<int>(cols, 0));

    // for (int i = 0; i < filas; i++) {
    //     for (int j = 0; j < cols; j++) {
    //         // Si es borde, lo ponemos a 1
    //         if (i == 0 || i == filas - 1 || j == 0 || j == cols - 1) {
    //             mapaMatriz[i][j] = 1;
    //         }
    //         // Si NO es borde y ambos i, j son pares => bloque
    //         else if ((i % 2 == 0) && (j % 2 == 0)) {
    //             mapaMatriz[i][j] = 1;
    //         }
    //         else {
    //             // Espacio libre
    //             mapaMatriz[i][j] = 0;
    //         }
    //     }
    // }
    
    // A continuación, creamos los nodos SÓLO para las celdas == 0
    // (ya que 1 será un bloque no pasable).
    std::vector<std::vector<Nodo*>> matrizNodos(filas, std::vector<Nodo*>(cols, nullptr));
    int contadorNodo = 0;
    filas = mapaMatriz.size();
    cols = mapaMatriz[0].size();

    for (int i = 1; i < filas-1; i++) {
        for (int j = 1; j < cols-1; j++) {
            if (mapaMatriz[i][j] == 0 || mapaMatriz[i][j] == 9) {
                // Creamos un nodo con ID = contadorNodo y posX=i, posY=j
                matrizNodos[i][j] = crearNodo(contadorNodo, i, j);
                contadorNodo++;
            }
        }
    }

    std::cout << "[Nodos creados]\n";

    // Creamos las conexiones (arriba, abajo, izquierda, derecha)
    // sólo entre las celdas que sí tienen nodo (== 0)
    for (int i = 1; i < filas-1; i++) {
        for (int j = 1; j < cols-1; j++) {
            if (matrizNodos[i][j] != nullptr) {
                // Arriba
                if (i > 0 && matrizNodos[i-1][j] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i-1][j], 1.0);
                }
                // Abajo
                if (i < filas - 1 && matrizNodos[i+1][j] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i+1][j], 1.0);
                }
                // Izquierda
                if (j > 0 && matrizNodos[i][j-1] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i][j-1], 1.0);
                }
                // Derecha
                if (j < cols - 1 && matrizNodos[i][j+1] != nullptr) {
                    matrizNodos[i][j]->addConexion(matrizNodos[i][j+1], 1.0);
                }
            }
        }
    }
    std::cout << "[Conexiones creadas]\n";

    // (Opcional) Imprimir la matriz de IDs para ver dónde hay -1 (bloque) y un ID (espacio)
    std::cout << "Matriz de Nodos (ID):\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrizNodos[i][j] != nullptr) {
                std::cout << std::setw(3) << matrizNodos[i][j]->getId() << " ";
            } else {
                std::cout << std::setw(3) << -1 << " ";
            }
        }
        std::cout << std::endl;
    }

    std::cout << "Conexiones entre Nodos:\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrizNodos[i][j] != nullptr) {
                std::cout << "Nodo " << matrizNodos[i][j]->getId() << " conexiones: ";
                const auto& conexiones = matrizNodos[i][j]->getConexiones();
                for (const auto& conexion : conexiones) {
                    std::cout << conexion->getTo()->getId() << " (costo: " << conexion->getCoste() << "), ";
                }
                std::cout << std::endl;
            }
        }
    }
}

