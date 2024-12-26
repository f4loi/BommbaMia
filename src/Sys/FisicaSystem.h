#ifndef FISICASYSTEM_H
#define FISICASYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "../utils/miVector3.h"

class FisicaSystem
{
public:
    void update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap);
    void alinearMovimiento(fisicaComponent &fisicas);
    MiVector3 alinearAlTile(const MiVector3 &position, float tileSize);
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
    MiVector3 checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2);
    void irrompibleCollision(EntityManager &em, Entity &e);
    void destruibleCollision(EntityManager &em, Entity &e);
    void bombaBloqueRompible(EntityManager &em);
    std::vector<MiVector3> getPosicionesCubos();
    std::vector<MiVector3> getGridCoordinates();
    void mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ);
    std::vector<Entity> calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS);
    void moverEntidad(EntityManager &em, Entity &e, float ax, float az);
};

#endif // FISICASYSTEM_H
