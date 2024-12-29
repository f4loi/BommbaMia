#ifndef FISICASYSTEM_H
#define FISICASYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../utils/miVector3.h"



class FisicaSystem
{
public:
    
    void update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, const std::vector<std::vector<int>> &mapMatrix);
    void moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, Entity &player, EntityManager &em);
    void alinearMovimiento(fisicaComponent &fisicas);
    MiVector3 alinearAlTile(const MiVector3 &position, float tileSize);
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
    MiVector3 checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2);
    void irrompibleCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix);
    void destruibleCollision(EntityManager &em, Entity &e);
    void bombaBloqueRompible(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix);
    std::vector<MiVector3> getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix);
    std::vector<MiVector3> getGridCoordinates();
    void mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ);
    std::vector<Entity> calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix);
    void moverEntidad(EntityManager &em, Entity &e, float ax, float az);
};

#endif // FISICASYSTEM_H
