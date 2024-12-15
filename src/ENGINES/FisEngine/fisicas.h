#ifndef PHYSICSENGINE_H
#define PHYSICSENGINE_H

#include "../ECS/EntityManager.h"
#include "../ECS/entity.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>



struct Physics{

    void update(EntityManager &em);
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
    Vector3 checkCollisionDirection(BoundingBOX& box1, BoundingBOX& box2);
    void irrompibleCollision(EntityManager &em, Entity &e);
    void destruibleCollision(EntityManager &em, Entity &e);
    void manageCollision(EntityManager &em, Entity &e, float colisionX, float colisionZ);
    std::vector<Vector3> getPosicionesCubos();
    std::vector<Entity> getBloquesDestruibles(EntityManager &em);
    std::vector<Vector3> getGridCoordinates();
    void snapToClosestCell(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ);

};


#endif  //  PHYSICSENGINE_H
