#ifndef GAMEPLAYSYSTEM_H
#define GAMEPLAYSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../CMP/PowerupComponent.h" // Incluye el archivo donde está PowerUpType
#include "../Sys/MapSystem.h"

class GameplaySystem
{
public:
    GameplaySystem(EntityManager &em) : em(em) {}

    void aplicarPowerUp(Entity &jugador, PowerUpType tipo);
    void moveOrDie();
    void rellenarBloquesDestruibles(MapSystem &mapSystem, float porcentaje);
    void recolocarPowerUps(MapSystem &mapSystem, std::vector<PowerUpType> collectedPowerUps);
    void setRondas(int rondas);
    int determinarGanadorNPC(int rondasNPC);
    int getRondasTotales() { return rondasTotales; }
    void aplicarModoFantasma(EntityManager &em, Entity &entidad);
    void aplicarModoFantasmaNPC(EntityManager &em, Entity &entidad);

    private : EntityManager &em;

    int rondasTotales = 3;
};

#endif