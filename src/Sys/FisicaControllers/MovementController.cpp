#include "MovementController.h"
#include "CollisionController.h"
#include <string>
#include <iostream>
#include <algorithm>
#include <cmath>



/*
    Mueve al Player por teclado (Arriba, abajo, izquierda, derecha)
    INPUT: &InputMap, Entity (el que se quiera manejar por teclado), EntityManager, mapMaptrix
    OUTPUT: nada
*/
void MovementController::moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, EntityManager &em, CollisionController &collisionController, const std::vector<std::vector<int>> &mapMatrix)
{
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    //posicion actual
    fisicaPlayer.nextX = fisicaPlayer.x;
    fisicaPlayer.nextZ = fisicaPlayer.z;

    //resetear la aceleración
    fisicaPlayer.ax = 0.0f;
    fisicaPlayer.az = 0.0f;

    //EJE X
    float oldNextX = fisicaPlayer.nextX;

    // Si pulsan moveRight/moveLeft, ajustamos nextX
    if (inputMap.at("moveRight")) {
        fisicaPlayer.nextX += fisicaPlayer.vx;
    } 
    else if (inputMap.at("moveLeft")) {
        fisicaPlayer.nextX -= fisicaPlayer.vx;
    }
    fisicaPlayer.updateSiguienteBB();

    // Comprobamos antes de mover que si el PLAYER chocaría contra algo al moverse
    bool colisionX = collisionController.collisionConBloques(fisicaPlayer.siguienteBB, em, mapMatrix);
    if (colisionX) {
        fisicaPlayer.nextX = oldNextX;  //si colisiona, no se mueve
    }

    //EJJE Z
    float oldNextZ = fisicaPlayer.nextZ; // Guardamos Z antes de movernos

    if (inputMap.at("moveUp")) {
        fisicaPlayer.nextZ -= fisicaPlayer.vz;
    }
    else if (inputMap.at("moveDown")) {
        fisicaPlayer.nextZ += fisicaPlayer.vz;
    }
    fisicaPlayer.updateSiguienteBB();

    // Comprobamos antes de mover que si el PLAYER chocaría contra algo al moverse
    bool colisionZ = collisionController.collisionConBloques(fisicaPlayer.siguienteBB, em, mapMatrix);
    if (colisionZ) {
        fisicaPlayer.nextZ = oldNextZ;  //Si choca, no se mueve
    
    }

    //Si no va a chocar, nextX/nextZ será la posición futura a la que se va a mover, si han chocado, la posición es la misma en la que están
    fisicaPlayer.x = fisicaPlayer.nextX;
    fisicaPlayer.z = fisicaPlayer.nextZ;

    fisicaPlayer.updateBoundingBox();
}


bool MovementController::isOnTileEnemy(float position, float tileSize, float velocity) {
    int tileIndex = static_cast<int>(position / tileSize);
    float exactTilePosition = tileIndex * tileSize;
    return std::abs(position - exactTilePosition) <= velocity; // Permitir un margen pequeño
}


// Actualiza la posición del NPC basándose en las velocidades
void MovementController::moverNPC(EntityManager &em)
{
    for(auto &npc : em.getEntities())
    {
        if(npc.type == EntityType::NPC)
        {
            auto &fisica = em.fisicas.get(npc.fisica_key);

            // Usamos ControlDeAcceleraccion2 para actualizar velocidades
            // MiVector3 velocity = ControlDeAcceleraccion2(fisica);

            // Actualizamos la posición del NPC
            fisica.x += fisica.vz;
            fisica.z += fisica.vx;
            if(isOnTileEnemy(fisica.x, 2.0f, 0.15f)){
                fisica.tileX = static_cast<int>(fisica.x / 2);
            }
            if(isOnTileEnemy(fisica.z, 2.0f, 0.15f)){
                fisica.tileZ = static_cast<int>(fisica.z / 2);
            }
    // std::cout<<"Estoy en la pos "<<fisica.tileX<<", "<<fisica.tileZ<<"\n";
        }        
    }
}