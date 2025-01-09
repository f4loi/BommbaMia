#include "bt.h"
#include "../Sys/MapSystem.h"
#include "../AlmondGE/EntityManager.h"
#include "../CMP/Entity.h"

// Implementación de Sequence
bool Sequence::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e) {
    std::cout << "EJECUTO NODO SECUENCIA\n";
    for (const auto& child : children) {
        if (!child->run(mapa, em, e)) {
            return false; // Fracaso si uno de los hijos falla
        }
    }
    return true; // Éxito si todos los hijos tienen éxito
}

// Implementación de Selector
bool Selector::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e) {
    std::cout << "EJECUTO NODO SELECTOR\n";
    for (const auto& child : children) {
        if (child->run(mapa, em, e)) {
            return true; // Éxito si uno de los hijos tiene éxito
        }
    }
    return false; // Fracaso si ninguno tiene éxito
}

// Implementación de Condition
Condition::Condition(ConditionType ctype) : conditionType(ctype) {}

bool Condition::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e) {
    bool r = true;
    std::cout<<"Ejecuto condicion\n";
    auto &fisicamia = em.fisicas.get(e.fisica_key);
    int miposx = fisicamia.tileX;
    int miposz = fisicamia.tileZ;

    for(Entity e : em.getEntities()) {
        if(e.type == EntityType::BOMBA) {
            auto &bombapos = em.fisicas.get(e.fisica_key);

            //SI LA BOMBA ESTA EN LA MISMA FILA QUE EL NPC
            if(bombapos.tileX == miposx) {
                std::cout<<"TENGO UNA BOMBA O ARRIBA O ABAJO\n";
                r = false;
            }
            if(bombapos.tileZ == miposz){
                std::cout<<"TENGO UNA BOMBA O A LA IZQUIERDA O A LA DCHA\n";
                r = false;
            }
        }
    }
    std::cout<<"El estado de la condicion es: "<<r<<"\n";

    return r;
}

// Implementación de Act
Act::Act(ActionType type) : actionType(type) {}

bool Act::run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e) {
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
