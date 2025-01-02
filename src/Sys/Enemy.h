#ifndef ENEMY_H
#define ENEMY_H

#include <vector>
#include "../utils/graph.h"
#include "../AlmondGE/EntityManager.h"

class Enemy
{
public:
    Enemy() = default;
    
    // Carga el camino que el NPC debe seguir
    void actualizarCamino(const std::vector<Conexion*>& camino, EntityManager &em);

    // Calcula el siguiente paso y teletransporta de un tile a otro
    void toMove(EntityManager &em, Entity &npc);


private:
    // Coordenadas de tile del NPC
    MiVector2 getPosNpcTile(EntityManager &em, Entity &npc);

private:
    std::vector<Conexion*> path;  // Camino devuelto por A*
    int currentIndex = 0;         // Índice de la conexión/nodo actual
};

#endif
