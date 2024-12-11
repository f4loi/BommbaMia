#include "graph.h"
#include <algorithm> // Para std::find_if
#include <stdexcept> // Para std::runtime_error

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
        // Verificar si ya existe la conexión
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
//_____________________________________//