#ifndef ENEMY_H
#define ENEMY_H

#include <vector>
#include "../utils/graph.h"
#include "../AlmondGE/EntityManager.h"

class Enemy
{
public:
    void toMove(EntityManager &em, Entity &npc);

    void update(EntityManager &em);

    MiVector2 posNpcByID(EntityManager &em);

    MiVector3 ControlDeAcceleraccion2(fisicaComponent &fisica);

    void actualizarCamino(std::vector<Conexion*>& camino, EntityManager &em, Entity &npc);

    bool isOnTileEnemy(float position, float tileSize, float velocity);

    void setSpeed(MiVector2 speed);


    

private:

    MiVector2 velocidad = {0.0f, 0.0f};
    MiVector2 lastVelocidad = {0.0f, 0.0f};
    MiVector2 speed = {0,0};

   
};

#endif
