#ifndef ENEMY_H
#define ENEMY_H

#include <vector>
#include "../utils/graph.h"
#include "../AlmondGE/EntityManager.h"

class Enemy
{
public:
    // // Calcula el movimiento hacia un objetivo
    // static Vector3 calcularMovimientoNPC(const Entity &npc, const Entity &objetivo, EntityManager &em);

    // // Mueve un NPC según una dirección
    // static void moverNPC(Entity &npc, Vector3 direccion, EntityManager &em);

    // Vector2 getPosTile(const Entity &target) const;

    void toMove(EntityManager &em, Entity &npc);

    void update(EntityManager &em);

    MiVector2 posNpcByID(EntityManager &em);

    MiVector3 ControlDeAcceleraccion2(fisicaComponent &fisica);

    void actualizarCamino(std::vector<Conexion*>& camino, EntityManager &em);


    // PROVISIONAL
    void actualizarVelocidadAleatoria();

private:
    EntityManager *em;

    MiVector2 velocidad = {0.0f, 0.0f};
    MiVector2 lastVelocidad = {0.0f, 0.0f};
    MiVector2 speed = {0,0};

   
};

#endif
