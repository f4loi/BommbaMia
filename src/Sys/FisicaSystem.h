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

    /**************** UPDATE **************/
    void update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, GameplaySystem &gameplaySystem);
    void actualizarExplosionRastro(float deltaTime, EntityManager &em, MapSystem &mapSystem);


    /**************** Movimiento **************/
    void moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, Entity &player, EntityManager &em, const std::vector<std::vector<int>> &mapMatrix);


    /**************** Colisiones ****************/
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);
    MiVector3 checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2);
    bool collisionConBloques(BoundingBOX &futureBB, EntityManager &em, const std::vector<std::vector<int>> &mapMatrix);
    bool irrompibleCollision(BoundingBOX &playerBB, const std::vector<std::vector<int>> &mapMatrix);
    bool destruibleCollision(BoundingBOX &playerBB, EntityManager &em);
    void collisionPersonajeRastroExplosion(EntityManager &em, MapSystem &mapSystem);
    void bombaBloqueRompible(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
    void collisionPersonajePowerUp(EntityManager &em, Entity &e, GameplaySystem &gameplaySystem);
    void collisionPersonajeBomba(EntityManager &em, Entity &e, MapSystem &mapSystem);

    /**************** Calcular ****************/
    std::vector<Entity> calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem);
    bool calcularExplosionConIrrompible(int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize);
    bool calcularExplosionConDestruible(int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager &em, float tileSize, bombaComponent &bombaPOS);
    bool calcularExplosionConBomba(int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize);
    bool calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize); 


    /**************** Power-up ****************/
    void procesarPowerUp(int tileValue, int tileX, int tileZ, const fisicaComponent &fisicaBloque, EntityManager &em, MapSystem &mapSystem);
    void empujarBomba(EntityManager &em, Entity &bomba, MiVector3 &direccionEnLaQueChoca, MapSystem &mapSystem);


    /**************** GETs ****************/
    std::vector<MiVector3> getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix);
    std::vector<MiVector3> getGridCoordinates();
    std::vector<ExplosionRastro> getExplosionRastros(EntityManager &em);

    



    void saveIaSystem(IASystem& iaSystem);

    bool isOnTileEnemy(float position, float tileSize, float velocity);
    void moverNPC(EntityManager& em);


    const std::vector<ExplosionRastro>& getExplosionRastros() const;

private:
    IASystem iaSystem;

};

#endif // FISICASYSTEM_H
