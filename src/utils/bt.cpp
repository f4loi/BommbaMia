#include "bt.h"
#include "../Sys/IAsystem.h"            // ahora sí puedes incluir IASystem
#include "../AlmondGE/EntityManager.h"   // y EntityManager
#include "../CMP/Entity.h"
#include "../Sys/MapSystem.h"


/*====================== HEURISTICS ====================================*/
//---------------// Heurística simple
//---------------class SimpleHeuristic : public Heuristics
//---------------{
//---------------public:
//---------------    double estimate(Nodo *current, Nodo *goal) const override
//---------------    {
//---------------        return 0;
//---------------    }
//---------------};
//---------------
//---------------SimpleHeuristic heuristic;



// Implementación de Sequence
bool Sequence::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem) {
    std::cout << "EJECUTO NODO SECUENCIA\n";
    for (const auto& child : children) {
        if (!child->run(mapa, em, e, iaSystem)) {
            return false; // Fracaso si uno de los hijos falla
        }
    }
    return true; // Éxito si todos los hijos tienen éxito
}

// Implementación de Selector
bool Selector::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem) {
    std::cout << "EJECUTO NODO SELECTOR\n";
    for (const auto& child : children) {
        if (child->run(mapa, em, e, iaSystem)) {
            return true; // Éxito si uno de los hijos tiene éxito
        }
    }
    return false; // Fracaso si ninguno tiene éxito
}

// Implementación de Condition
Condition::Condition(ConditionType ctype) : conditionType(ctype) {}

bool Condition::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem) {
    bool r = true;
    std::cout<<"Ejecuto condicion\n";
    auto &fisicamia = em.fisicas.get(e.fisica_key);
    int miposx = fisicamia.tileX;
    int miposz = fisicamia.tileZ;

    for(Entity e : em.getEntities()) {
        if(e.type == EntityType::BOMBA) {
            auto &bombapos = em.fisicas.get(e.fisica_key);

            //SI LA BOMBA ESTA EN LA MISMA FILA QUE EL NPC
            if(bombapos.tileX == miposx && abs(bombapos.tileZ - miposz) <= 3) {
                std::cout<<"TENGO UNA BOMBA ARRIBA O ABAJO\n";
                r = false;
                for(int i=1; i<3; i++) {
                    if(bombapos.tileZ > miposz && mapa[miposz+i][miposx] == 1) {
                        std::cout<<"TENGO UN MURO ABAJO\n";
                        r = true;
                        break;
                    }
                    if(bombapos.tileZ < miposz && mapa[miposz-i][miposx] == 1) {
                        std::cout<<"TENGO UN MURO ARRIBA\n";
                        r = true;
                        break;
                    }
                // r = false;
                }
            }
                if(bombapos.tileZ == miposz && abs(bombapos.tileX - miposx) <= 3) {
                std::cout<<"TENGO UNA BOMBA IZQUIERDA O DERECHA\n";
                r = false;
                for(int i=1; i<3; i++) {
                    if(bombapos.tileX > miposx && mapa[miposz][miposx+i] == 1) {
                        std::cout<<"TENGO UN MURO DERECHA\n";
                        r = true;
                        break;
                    }
                    if(bombapos.tileX < miposx && mapa[miposz][miposx-i] == 1) {
                        std::cout<<"TENGO UN MURO IZQUIERDA\n";
                        r = true;
                        break;
                    }
                }
            }
        }
    }
    std::cout<<"El estado de la condicion es: "<<r<<"\n";

    return r;
}

// Implementación de Act
Act::Act(ActionType type) : actionType(type) {}

bool Act::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem) {
    // Manejo de acciones con un switch
    switch (actionType) {
        case ActionType::PonerseACubierto:
            std::cout << "ACCIÓN: Ponerse a cubierto\n";
            
            return true;
        case ActionType::IrAlDestino:
            std::cout << "ACCIÓN: Ir al destino\n";
            return true;
        case ActionType::PonerBomba:
            std::cout << "ACCIÓN: Poner bomba\n";
            return true;
        default:
            std::cout << "ACCIÓN: Desconocida\n";
            return false;
    }
}
