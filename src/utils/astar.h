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

// Heurística simple
class SimpleHeuristic : public Heuristics {
public:
    double estimate(Nodo *current, Nodo *goal) const override
    {
        return 0;
    }
};

class AStar {
    public:
        static std::vector<Conexion*> pathfindAStar(const Grafo& grafo, Nodo* current, Nodo* goal, const Heuristics& heuristico);
};

#endif //ASTAR_H