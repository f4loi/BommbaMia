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