#ifndef FISICASYSTEM_H
#define FISICASYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../utils/miVector3.h"

class MapSystem;
class GameplaySystem;

class FisicaSystem
{
public:
    
    // void moverEntityContinuo(Entity &entity,EntityManager &em, MapSystem &mapSystem, float deltaTime);
    // void procesarInput(EntityManager &em,const std::unordered_map<std::string, bool> &inputMap, Entity &player, MapSystem &mapSystem);
    // void update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, float deltaTime);

    //================================== dani ==================================
    void update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, GameplaySystem &gameplaySystem);
    void moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, Entity &player, EntityManager &em);
    void alinearMovimiento(fisicaComponent &fisicas);
    MiVector3 alinearAlTile(const MiVector3 &position, float tileSize);
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
    MiVector3 checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2);
    void entidadBloqueCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix);
    void irrompibleCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix);
    void destruibleCollision(EntityManager &em, Entity &e);
    void bombaBloqueRompible(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
    std::vector<MiVector3> getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix);
    std::vector<MiVector3> getGridCoordinates();
    void mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ);

    void collisionPersonajePowerUp(EntityManager &em, Entity &e, GameplaySystem &gameplaySystem);
    void collisionPersonajeBomba(EntityManager &em, Entity &e);

    
    /*********  Calcular colsiones de la explosión  **********/
    std::vector<Entity> calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix);
    bool calcularExplosionConIrrompible(int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize);
    bool calcularExplosionConDestruible(int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager &em, float tileSize);
    bool calcularExplosionConBomba(int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize);
    bool calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize);
    /*********************************************************/
};

#endif // FISICASYSTEM_H
