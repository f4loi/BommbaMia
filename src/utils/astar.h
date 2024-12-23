#ifndef ASTAR_H
#define ASTAR_H

#include "graph.h"
// #include <vector>
#include <unordered_map>
#include <algorithm>

class Heuristics {
    public:
        virtual double estimate (Nodo* current, Nodo* goal) const = 0;  
};

class AStar {
    public:
        static std::vector<Conexion*> pathfindAStar(Grafo& grafo, Nodo* current, Nodo* goal, const Heuristics& heuristico);
};

#endif //ASTAR_H