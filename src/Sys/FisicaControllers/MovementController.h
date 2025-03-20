#ifndef MOVEMENTCONTROLLER_H
#define MOVEMENTCONTROLLER_H

#include "../../AlmondGE/EntityManager.h"
#include "../../utils/miVector3.h"

class CollisionController;

class MovementController{
public:
    void moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, EntityManager &em, CollisionController &collisionController, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
    void moverEntity(EntityManager& em, Entity& e);
    void desplazarMovimientoVertical(EntityManager& em, Entity& e, bool moveLeft, bool moveRight, bool moveUp, bool moveDown, CollisionController &collisionController, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
    void desplazarMovimientoLateral(EntityManager& em, Entity& e, bool moveLeft, bool moveRight, bool moveUp, bool moveDown, CollisionController &collisionController, const std::vector<std::vector<int>> &mapMatrix,  MapSystem &mapSystem);

    void moverNPC(EntityManager& em);

    void moverFoco(const std::unordered_map<std::string, bool> &inputMap, EntityManager &em, CollisionController &collisionController, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);

private:
    bool isOnTileEnemy(float position, float tileSize, float velocity);

};

#endif