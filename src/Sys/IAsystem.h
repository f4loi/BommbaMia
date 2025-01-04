#ifndef IASYSTEM_H
#define IASYSTEM_H

#include "../utils/graph.h"
#include "../utils/astar.h"
#include <vector>
#include <unordered_map>

class IASystem {
private:
    Grafo grafo;  // Instancia del grafo usado por el sistema de IA

public:
    // Inicialización del sistema
    void init(const std::vector<std::vector<int>> mapSystem);  // Configura los nodos y conexiones del grafo

    // Métodos para manejar el grafo
    Nodo* agregarNodo(int x, int y);
    void agregarConexion(int idDesde, int idHacia, double coste);

    // Métodos de búsqueda
    std::vector<Conexion*> encontrarCamino(int idInicio, int idObjetivo, const Heuristics& heuristica);

    // Métodos auxiliares
    Nodo* obtenerNodoPorId(int id) const;

    Grafo& getGrafo() { return grafo; }
};

#endif // IASYSTEM_H
