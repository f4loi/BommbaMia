#ifndef PHYSICSENGINE_H
#define PHYSICSENGINE_H

#include "../AlmondGE/EntityManager.h"
#include "../ECS/entity.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>



struct Physics{

    void update(EntityManager &em);
    //
    void alinearMovimiento(fisicaComponent &fisicas);
    Vector3 alinearAlTile(const Vector3& position, float tileSize);
    //
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
    Vector3 checkCollisionDirection(BoundingBOX& box1, BoundingBOX& box2);
    void irrompibleCollision(EntityManager &em, Entity &e);
    void destruibleCollision(EntityManager &em, Entity &e);
    void bombaBloqueRompible(EntityManager &em);
    std::vector<Vector3> getPosicionesCubos();
    std::vector<Vector3> getGridCoordinates();
    void mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ);
    std::vector<Entity> calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS);


    //private:
    //std::vector<float> posicionesCubosIrrompibles;
};


#endif  //  PHYSICSENGINE_H