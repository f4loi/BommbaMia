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
void MovementController::moverEntityPorTeclado(const std::unordered_map<std::string, bool>& inputMap, EntityManager &em, CollisionController &collisionController, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem){
    
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    // Inicializamos next con la posición actual
    fisicaPlayer.nextX = fisicaPlayer.x;
    fisicaPlayer.nextZ = fisicaPlayer.z;

    // --- Detectar qué teclas están activas ---
    bool moveRight = inputMap.at("moveRight");
    bool moveLeft = inputMap.at("moveLeft");
    bool moveDown = inputMap.at("moveDown");
    bool moveUp = inputMap.at("moveUp");
    
    bool moviendoX = moveRight || moveLeft;
    bool moviendoZ = moveDown || moveUp;
    bool hayInput = moviendoX || moviendoZ;  // Si hay alguna tecla presionada

    // --- Eje X ---
    if (moviendoX) {
        if (moveRight) {
            if (fisicaPlayer.vx < 0){
                fisicaPlayer.vx = std::min(fisicaPlayer.maxSpeed, -fisicaPlayer.vx);
            }
            fisicaPlayer.vx = std::min(fisicaPlayer.vx + fisicaPlayer.ax, fisicaPlayer.maxSpeed);
        } 
        else if (moveLeft) {
            if (fisicaPlayer.vx > 0){
                fisicaPlayer.vx = std::max(-fisicaPlayer.maxSpeed, -fisicaPlayer.vx);
            }
            fisicaPlayer.vx = std::max(fisicaPlayer.vx - fisicaPlayer.ax, -fisicaPlayer.maxSpeed);
        }
    } 
    else {
        fisicaPlayer.vx = 0.0f; // Si no hay input en X, detener movimiento horizontal
    }

    // --- Eje Z ---
    if (moviendoZ) {
        if (moveDown) {
            if (fisicaPlayer.vz < 0){
                fisicaPlayer.vz = std::min(fisicaPlayer.maxSpeed, -fisicaPlayer.vz);
            }
            fisicaPlayer.vz = std::min(fisicaPlayer.vz + fisicaPlayer.az, fisicaPlayer.maxSpeed);
        } 
        else if (moveUp) {
            if (fisicaPlayer.vz > 0){
                fisicaPlayer.vz = std::max(-fisicaPlayer.maxSpeed, -fisicaPlayer.vz);
            }
            fisicaPlayer.vz = std::max(fisicaPlayer.vz - fisicaPlayer.az, -fisicaPlayer.maxSpeed);
        }
    } 
    else {
        fisicaPlayer.vz = 0.0f; // Si no hay input en Z, detener movimiento vertical
    }

    // --- Aplicar el movimiento ---
    float oldNextX = fisicaPlayer.nextX;
    fisicaPlayer.nextX += fisicaPlayer.vx;
    fisicaPlayer.updateSiguienteBB();

    bool colisionX = collisionController.collisionConBloques(player, em, mapMatrix, mapSystem);
    if (colisionX) {
        fisicaPlayer.nextX = oldNextX;
        fisicaPlayer.chocaX = true; //para el debugger visual de las fisicas
        if (!hayInput){
            fisicaPlayer.vx = 0.0f; // Solo detener si no hay más input
        }
    }else{
        fisicaPlayer.chocaX = false;
    }

    float oldNextZ = fisicaPlayer.nextZ;
    fisicaPlayer.nextZ += fisicaPlayer.vz;
    fisicaPlayer.updateSiguienteBB();

    bool colisionZ = collisionController.collisionConBloques(player, em, mapMatrix, mapSystem);
    if (colisionZ) {
        fisicaPlayer.nextZ = oldNextZ;
        fisicaPlayer.chocaZ = true; //para el debugger visual de las fisicas
        if (!hayInput){
            fisicaPlayer.vz = 0.0f; // Solo detener si no hay más input
        }
    }else{
        fisicaPlayer.chocaZ = false;
    }

    // --- Mover la entidad ---
    moverEntity(em, player);
}



void MovementController::moverEntity(EntityManager &em, Entity &e) {
    auto &jugador = em.fisicas.get(e.fisica_key);

    jugador.x = jugador.nextX;
    jugador.z = jugador.nextZ;

    jugador.updateBoundingBox();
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