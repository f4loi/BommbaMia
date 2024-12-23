#include "astar.h"
#include "graph.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>

// NodoRecord almacena información temporal sobre el camino para A*
struct NodoRecord {
    Nodo* nodo;
    Conexion* conexion;
    double costSoFar;
    double estimatedCost;

    bool operator<(const NodoRecord& otro) const {
        return estimatedCost < otro.estimatedCost;
    }

    bool operator==(const NodoRecord& otro) const {
        // Uso de && en lugar de comas para comparar correctamente todas las condiciones
        return (nodo == otro.nodo) && (conexion == otro.conexion) && (costSoFar == otro.costSoFar);
    }
};

// Clase de apoyo para almacenar los registros (record) de A*
class PathFindingList {
private:
    std::vector<NodoRecord> records;

public:
    void add(NodoRecord& nuevoRecord) {
        records.push_back(nuevoRecord);
    }

    void remove(NodoRecord& borraRecord) {
        records.erase(std::remove(records.begin(), records.end(), borraRecord), records.end());
    }

    NodoRecord* find(Nodo* nodo) {
        auto it = std::find_if(records.begin(), records.end(), [nodo](const NodoRecord& record) {
            return record.nodo == nodo;
        });
        return it != records.end() ? &(*it) : nullptr;
    }

    bool contain(Nodo* nodo) const {
        return std::any_of(records.begin(), records.end(), [nodo](const NodoRecord& record) {
            return record.nodo == nodo;
        });
    }

    NodoRecord smallestElement() const {
        return *std::min_element(records.begin(), records.end());
    }

    bool empty() const {
        return records.empty();
    }
};

std::vector<Conexion*> AStar::pathfindAStar(Grafo& grafo, Nodo* start, Nodo* goal, const Heuristics& heurisico) {
    PathFindingList open;
    PathFindingList closed;

    NodoRecord startRecord;
    startRecord.nodo = start;
    startRecord.conexion = nullptr;
    startRecord.costSoFar = 0;
    startRecord.estimatedCost = heurisico.estimate(start, goal);

    open.add(startRecord);

    NodoRecord nodoActual;

    // Bucle principal de A*
    while(!open.empty()) {
        nodoActual = open.smallestElement();
        if(nodoActual.nodo == goal) {
            // Si llegamos al goal, salimos del bucle
            break;
        }

        auto conexiones = grafo.getConexiones(nodoActual.nodo);

        for (auto conexion : conexiones) {
            Nodo* nodoFinal = conexion->getTo();
            double costeNodoFinal = nodoActual.costSoFar + conexion->getCoste();

            NodoRecord* recordNodoFinal = nullptr;
            double heuristicoNodoFinal = 0;

            if (closed.contain(nodoFinal)) {
                // Si el nodo conectado está en la lista cerrada
                recordNodoFinal = closed.find(nodoFinal);
                if (recordNodoFinal->costSoFar <= costeNodoFinal) continue;
                // Si encontramos uno mejor, lo quitamos de la cerrada
                closed.remove(*recordNodoFinal);
                heuristicoNodoFinal = recordNodoFinal->estimatedCost - recordNodoFinal->costSoFar;

            } else if (open.contain(nodoFinal)) {
                // Si el nodo conectado está en la lista abierta (corrección: buscar en open, no en closed)
                recordNodoFinal = open.find(nodoFinal);
                if (recordNodoFinal->costSoFar <= costeNodoFinal) continue;
                heuristicoNodoFinal = recordNodoFinal->estimatedCost - recordNodoFinal->costSoFar;

            } else {
                // Si el nodo no está ni en la abierta ni en la cerrada, creamos un nuevo record
                recordNodoFinal = new NodoRecord();
                recordNodoFinal->nodo = nodoFinal;
                heuristicoNodoFinal = heurisico.estimate(nodoFinal, goal);
            }

            // Actualizamos los valores del record
            recordNodoFinal->costSoFar = costeNodoFinal;
            recordNodoFinal->conexion = conexion;
            recordNodoFinal->estimatedCost = costeNodoFinal + heuristicoNodoFinal;

            // Si el nodo no está en la lista abierta, lo añadimos
            if (!open.contain(nodoFinal)) {
                open.add(*recordNodoFinal);
            }
        }

        // Movemos nodoActual de la lista abierta a la cerrada
        open.remove(nodoActual);
        closed.add(nodoActual);
    }

    // Si no llegamos al goal, no hay camino
    if (nodoActual.nodo != goal) return {};

    // Reconstruimos el camino recorriendo los nodos desde el goal hacia atrás
    std::vector<Conexion*> camino;
    while (nodoActual.nodo != start) {
        camino.push_back(nodoActual.conexion);
        nodoActual.nodo = nodoActual.conexion->getFrom();
        // Buscamos el record del nodo anterior en la cerrada para continuar
        NodoRecord* anterior = closed.find(nodoActual.nodo);
        if (!anterior) {
            // Si por alguna razón no encontramos el anterior, no hay camino válido
            return {};
        }
        nodoActual = *anterior;
    }

    std::reverse(camino.begin(), camino.end());
    return camino;
}
