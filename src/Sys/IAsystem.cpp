#include "IAsystem.h"
#include <iostream>

// Inicializa el grafo con nodos y conexiones
void IASystem::init(const std::vector<std::vector<int>> mapSystem)
{
    grafo.inicializar(mapSystem); // Llama al método `inicializar` del grafo para crear nodos y conexiones
}

// Agrega un nodo al grafo
Nodo *IASystem::agregarNodo(int x, int y)
{
    auto nodo = grafo.crearNodo(grafo.getLastNodoId() + 1, x, y);
    grafo.instalarNodo(x,y);
    return nodo;
}

// Agrega una conexión entre dos nodos en el grafo
void IASystem::agregarConexion(int idDesde, int idHacia, double coste)
{
    Nodo *nodoDesde = grafo.getNodoById(idDesde);
    Nodo *nodoHacia = grafo.getNodoById(idHacia);

    if (!nodoDesde || !nodoHacia)
    {
        throw std::runtime_error("Los nodos especificados no existen.");
    }

    nodoDesde->addConexion(nodoHacia, coste);
}

// Encuentra un camino utilizando el algoritmo A*
std::vector<Conexion *> IASystem::encontrarCamino(int idInicio, int idObjetivo, const Heuristics &heuristica)
{
    Nodo *inicio = grafo.getNodoById(idInicio);
    Nodo *objetivo = grafo.getNodoById(idObjetivo);

    if (!inicio || !objetivo)
    {
        std::cerr << "Error: Nodos de inicio o objetivo no válidos.\n";
        return {};
    }

    return AStar::pathfindAStar(grafo, inicio, objetivo, heuristica);
}

// Obtiene un nodo por su ID
Nodo *IASystem::obtenerNodoPorId(int id) const
{
    return grafo.getNodoById(id);
}
