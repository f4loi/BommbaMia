#ifndef FISICASYSTEM_H
#define FISICASYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../utils/miVector3.h"
#include "IAsystem.h"
#include "FisicaControllers/MovementController.h"
#include "FisicaControllers/CollisionController.h"
#include "FisicaControllers/ExplosionController.h"




class MapSystem;
class GameplaySystem;

class FisicaSystem
{
public:

    FisicaSystem();

    void init(EntityManager& em);

    void update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, GameplaySystem &gameplaySystem);

    void bombaBloqueRompible(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
   
    bool calcularExplosionConBomba(int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize);
    bool calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize);

    std::vector<MiVector3> getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix);
    std::vector<MiVector3> getGridCoordinates();
    std::vector<ExplosionRastro> getExplosionRastros(EntityManager &em);

    void comprobarColisionEstuneo(EntityManager& em, Entity& e);
    void actualizarEstuneo(EntityManager& em, float deltaTime);

    void saveIaSystem(IASystem& iaSystem);

private:
    CollisionController collisionController;
    MovementController  movementController;
    ExplosionController explosionController;

    IASystem iaSystem;

    //Entity player;
    fisicaComponent fisicaPlayer;

};

#endif // FISICASYSTEM_H
