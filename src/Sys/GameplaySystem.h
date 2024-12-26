#ifndef GAMEPLAYSYSTEM_H
#define GAMEPLAYSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../CMP/Entity.h"
#include "../CMP/PowerupComponent.h" // Incluye el archivo donde está PowerUpType

class GameplaySystem {
public:
    GameplaySystem(EntityManager &em) : em(em) {}

    void aplicarPowerUp(Entity &jugador, PowerUpType tipo);
    void moveOrDie();

private:
    EntityManager &em;
};

#endif