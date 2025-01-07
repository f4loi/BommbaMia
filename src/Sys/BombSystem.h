#ifndef BOMBSYSTEM_H
#define BOMBSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../ENGINES/AlmondSE/FmodSoundEngine.h"

class BombSystem {
public:
    // Creación de bomba
    void crearBomba(const Entity &jugador, EntityManager &em);

    // Actualización general de bombas: reduce lifetime, explota, etc.
    void updateBombs(EntityManager &em, FmodSoundEngine &soundEngine, float deltaTime);

    // Eliminación de bombas explotadas
    void removeBombs(EntityManager &em, const std::vector<int> &ids);
};

#endif
