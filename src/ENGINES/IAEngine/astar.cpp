#include "astar.h"

struct NodoRecord {
    Nodo* nodo;
    Conexion* conexion;
    double costSoFar;
    double estimatedCost;

    bool operator<(const NodoRecord& otro) const {
        return estimatedCost < otro.estimatedCost;
    }

    bool operator==(const NodoRecord& otro) const {
        return  nodo == otro.nodo, 
                conexion == otro.conexion, 
                costSoFar == otro.costSoFar;
    }
};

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

    while( !open.empty() ) {                    //Mientras que la lista de abiertos este llena iteramos
        nodoActual = open.smallestElement();    //Nuestro nodo a calcular siempre sera el mas pequeño en la lista de abiertos, que suspuestamente deberia ser el mejor
        if( nodoActual.nodo == goal ) break;    //Si llegamos al nodo goal se cerramos algoritmo.

        auto conexiones = grafo.getConexiones(nodoActual.nodo); //Devuelve un vector con punteros a todas las conexiones de el nodo a calcular.

        for ( auto conexion : conexiones ) {    //Iteramos con cada conexcion del nodo a calcular
            Nodo* nodoFinal = conexion->getTo();
            double costeNodoFinal = nodoActual.costSoFar + conexion->getCoste();    //Coste hasta desde el actual hasta su conexion

            NodoRecord* recordNodoFinal = nullptr;
            double  heuristicoNodoFinal = 0;

            if( closed.contain(nodoFinal) ) {       //Si el nodo conectado estaba ya en la lista cerrada...
                recordNodoFinal = closed.find(nodoFinal);
                if ( recordNodoFinal->costSoFar <= costeNodoFinal ) continue;  
                closed.remove(*recordNodoFinal);
                heuristicoNodoFinal = recordNodoFinal->estimatedCost - recordNodoFinal->costSoFar;

            } else if( open.contain(nodoFinal)) {   //Si el nodo conectado estaba ya en la lista abierta...
                recordNodoFinal = closed.find(nodoFinal);
                if ( recordNodoFinal->costSoFar <= costeNodoFinal ) continue;  

                heuristicoNodoFinal = recordNodoFinal->estimatedCost - recordNodoFinal->costSoFar;

            }else {                                 //Si no se encuentra en ninguna lista...
                recordNodoFinal = new NodoRecord();
                recordNodoFinal->nodo = nodoFinal;
                heuristicoNodoFinal = heurisico.estimate(nodoFinal, goal);
            }

            recordNodoFinal->costSoFar = costeNodoFinal;
            recordNodoFinal->conexion = conexion;
            recordNodoFinal->estimatedCost = costeNodoFinal + heuristicoNodoFinal;

            if( !open.contain(nodoFinal)) {
                open.add(*recordNodoFinal);
            }
        }

        open.remove(nodoActual);
        closed.add(nodoActual);
    }

    if (nodoActual.nodo != goal) return {};

    std::vector<Conexion*> camino;

    while( nodoActual.nodo != start ) {
        camino.push_back(nodoActual.conexion);
        nodoActual.nodo = nodoActual.conexion->getFrom();
        nodoActual = *closed.find(nodoActual.nodo);
    }

    std::reverse(camino.begin(), camino.end());
    return camino;
}