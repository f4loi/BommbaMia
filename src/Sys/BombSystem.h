#ifndef BOMBSYSTEM_H
#define BOMBSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../CMP/Entity.h"
#include "../ENGINES/musicEngine/audioManager.h"

class BombSystem {
public:
    // Creación de bomba
    void crearBomba(const Entity &jugador, EntityManager &em);

    // Actualización general de bombas: reduce lifetime, explota, etc.
    void updateBombs(EntityManager &em, AudioSystem &audioSystem, float deltaTime);

    // Eliminación de bombas explotadas
    void removeBombs(EntityManager &em, const std::vector<int> &ids);

    // (Si lo deseas) Función para propagar explosiones
    // ...
};

#endif
