#ifndef ENEMY_H
#define ENEMY_H

#include <vector>
#include "../utils/graph.h"
#include "../AlmondGE/EntityManager.h"


// Clase Enemy minimal
class Enemy
{
public:
    Enemy() = default;
    
    // Actualiza la "velocidad en tiles" según el camino de A*
    void actualizarCamino(std::vector<Conexion*>& camino, EntityManager &em);

    // Pasa (velocidad.x, velocidad.y) a la física del NPC (ax, az)
    void toMove(EntityManager &em, Entity &npc);

    // Aplica la aceleración al NPC (control de vx, vz) y mueve en (x,z)
    void update(EntityManager &em);

private:
    // Devuelve las coordenadas de cuadrícula (tile) del NPC (asumiendo ID = 1)
    MiVector2 getPosNpcTile(EntityManager &em);

    // Se encarga de (vx, vz) = clamp(vx+ax) y si ax=0 => vx=0, etc.
    MiVector3 controlAceleracion(fisicaComponent &fisica);

    // Esta velocidad (en ejes X/Y de la cuadrícula) se setea al NPC
    // y se aplica en "toMove()" → fisica.ax/az → "update()".
    MiVector2 velocidad = {0.0f, 0.0f};
};

#endif
