#ifndef FISICASYSTEM_H
#define FISICASYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "../utils/miVector3.h"
#include "IAsystem.h"

class MapSystem;
class GameplaySystem;

class FisicaSystem
{
public:

    void handleExplosionRastroCollisions(EntityManager &em, MapSystem &mapSystem);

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

    void collisionPersonajeBomba(EntityManager &em, Entity &e, MapSystem &mapSystem);
    void empujarBomba(EntityManager &em, Entity &bomba, MiVector3 &direccionEnLaQueChoca, MapSystem &mapSystem);
    bool verificarColisionBomba(Entity &bomba, EntityManager &em, MapSystem &mapSystem);
    /*********  Calcular colsiones de la explosión  **********/
    std::vector<Entity> calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix);
    bool calcularExplosionConIrrompible(int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize);
    bool calcularExplosionConDestruible(int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager &em, float tileSize, bombaComponent &bombaPOS);
    bool calcularExplosionConBomba(int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize);
    bool calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize);
    void updateExplosionRastros(float deltaTime, MapSystem &mapSystem);
    /*********************************************************/

    void saveIaSystem(IASystem& iaSystem);

    const std::vector<ExplosionRastro>& getExplosionRastros() const;

private:
    std::vector<ExplosionRastro> explosionRastros;
    IASystem iaSystem;

};

#endif // FISICASYSTEM_H
