#ifndef GAMEPLAYSYSTEM_H
#define GAMEPLAYSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../CMP/Entity.h"

enum class PowerUpType {
    BOMB_UP,
    BOMB_DOWN,
    EXP_RANGE_UP,
    EXP_RANGE_DOWN,
    EXP_RANGE_MAX,
    SPEED_UP,
    SPEED_DOWN
};

class GameplaySystem {
public:
    GameplaySystem(EntityManager &em) : em(em) {}

    void aplicarPowerUp(Entity &jugador, PowerUpType tipo);
    void moveOrDie();

private:
    EntityManager &em;
};

#endif
