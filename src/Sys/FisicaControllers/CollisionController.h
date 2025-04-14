#ifndef COLLISIONCONTROLLER_H
#define COLLISIONCONTROLLER_H

#include "../../AlmondGE/EntityManager.h"
#include "../../utils/miVector3.h"

class GameplaySystem;

class CollisionController{
    public:
        bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
        MiVector3 checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2);
        bool collisionConBloques(Entity &e, EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
        bool collisionConBloques(BoundingBOX bb, EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
        bool irrompibleCollision(BoundingBOX &playerBB, const std::vector<std::vector<int>> &mapMatrix);
        bool destruibleCollision(BoundingBOX &playerBB, EntityManager &em);
        bool collisionConBordes(EntityManager& em, Entity &e, MapSystem &mapSystem);
        bool bombPlayerCollision(BoundingBOX &playerBB, EntityManager &em);
        void recogerPowerUp (EntityManager &em, GameplaySystem &gameplaySystem);
        void collisionPersonajePowerUp(EntityManager &em, Entity &e, GameplaySystem &gameplaySystem);
        void collisionPersonajeBomba(EntityManager &em, Entity &e, MapSystem &mapSystem);
        void empujarBomba(EntityManager &em, Entity &bomba, MiVector3 &direccionEnLaQueChoca, MapSystem &mapSystem);

        std::vector<MiVector3> getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix);
        std::vector<MiVector3> getPosicionesCubosBordes(const std::vector<std::vector<int>> &mapMatrix);

    
};

#endif