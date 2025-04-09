#include "FisicaSystem.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "MapSystem.h"
#include "GameplaySystem.h"
#include "../utils/Const.h"
#include "../ENGINES/GraphicEngine/motorGrafico.h"


FisicaSystem::FisicaSystem() : collisionController(), movementController(), explosionController() {}

void FisicaSystem::init(EntityManager &em){
    // player = em.getEntityOfType(EntityType::PLAYER);
    // fisicaPlayer = em.fisicas.get(player.fisica_key);
}


void FisicaSystem::update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, GameplaySystem &gameplaySystem){
    // Obtiene el mapa
    const auto &mapMatrix = mapSystem.getMap(); 

    // Actualizar físicas del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    fisicaPlayer = em.fisicas.get(player.fisica_key);

    if(!fisicaPlayer.esFantasma){
        // mover al player
        movementController.moverEntityPorTeclado(inputMap, em, collisionController, mapMatrix, mapSystem);
        movementController.moverNPC(em);
    
        //collisionController.collisionPersonajePowerUp(em, player, gameplaySystem);
        collisionController.collisionPersonajeBomba(em, player, mapSystem);
    }
    else{
        movementController.moverFoco(inputMap, em, collisionController, mapMatrix, mapSystem);
        movementController.moverNPC(em);
        comprobarColisionEstuneo(em, player);
    }

    //Maneja las colisiones del personaje
    collisionController.recogerPowerUp(em, gameplaySystem);
    //Maneja las explosiones de la bomba
    explosionController.bombaBloqueRompible(em, mapMatrix, mapSystem);
    explosionController.collisionPersonajeRastroExplosion(em, mapSystem);

    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    //float tiempo = GetFrameTime(); //////////////////////////////////////
    //float tiempo = motorRaylib.getMotorDeJuego().getTiempoAcumulado();
    float tiempo = 0.016f;
    actualizarEstuneo(em, tiempo); //////////////////////////////////////

    explosionController.actualizarExplosionRastro(tiempo, em, mapSystem);

}

void FisicaSystem::comprobarColisionEstuneo(EntityManager& em, Entity& e){
    auto &jugador = em.fisicas.get(e.fisica_key);
    for(auto& npc : em.getEntitiesByType(EntityType::NPC)){
        auto &fisicaNPC = em.fisicas.get(npc.fisica_key);
        if(jugador.cargaCompletada){
            if(collisionController.checkBoxesCollision(jugador.boundingBox, fisicaNPC.boundingBox)){
                fisicaNPC.esta_estuneado = true;
                fisicaNPC.tiempoEstuneado = 0.0f;
            }
        }
        // if(fisicaNPC.esta_estuneado){
        //     //TENGO QUE CAMBIARLO POR EL GETFRAMETIME DEL NUEVO MOTOR
        // }
    }
}

void FisicaSystem::actualizarEstuneo(EntityManager& em, float tiempo){

    for (auto& npc : em.getEntitiesByType(EntityType::NPC)) {
        auto &fisicaNPC = em.fisicas.get(npc.fisica_key);
        
        if (fisicaNPC.esta_estuneado) {
            fisicaNPC.tiempoEstuneado += tiempo;
            
            if (fisicaNPC.tiempoEstuneado >= 1.5f) {
                fisicaNPC.esta_estuneado = false;
                fisicaNPC.tiempoEstuneado = 0.0f;
            }
        }
    }
}


/*
    Obtiene las posiciones de los cubos irrompibles según la matriz (en la matriz estos bloques son el '1')
    INPUT: std::vector<std::vector<int>> mapMatrix (matriz que representa el mapa)
    OUTPUT: std::vector<MiVector3> (vector con las posiciones de los cubos)
*/
std::vector<MiVector3> FisicaSystem::getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix)
{
    std::vector<MiVector3> posiciones;

    // Parámetros de la cuadrícula
    float tileSize = 2.0f;

    // Recorrer la matriz para obtener posiciones de cubos (valor 1)
    for (int i = 0; i < mapMatrix.size(); i++) // Filas
    {
        for (int j = 0; j < mapMatrix[i].size(); j++) // Columnas
        {
            if (mapMatrix[i][j] == 1) // Solo cubos no destructibles
            {
                MiVector3 cubePos = {j * tileSize, 0.0f, i * tileSize};
                posiciones.push_back(cubePos);
            }
        }
    }

    return posiciones;
}


/*
    Genera las coordenadas de la cuadrícula de tiles.
    INPUT: nada
    OUTPUT: std::vector<MiVector3> (coordenadas de la cuadrícula)
*/
std::vector<MiVector3> FisicaSystem::getGridCoordinates()
{
    float tileSize = 2.0f;
    int gridWidth = 13;
    int gridHeight = 11;

    float startX = 1.0f;
    float startZ = 1.0f;

    std::vector<MiVector3> gridCoordinates;

    for (int z = 0; z < gridHeight; z++)
    {

        for (int x = 0; x < gridWidth; x++)
        {
            float coordX = startX + (x * tileSize) + (tileSize * 0.5f);
            float coordZ = startZ + (z * tileSize) + (tileSize * 0.5f);
            gridCoordinates.push_back(MiVector3{coordX, 0.0f, coordZ});
        }
    }

    return gridCoordinates;
}


std::vector<ExplosionRastro> FisicaSystem::getExplosionRastros(EntityManager &em){
    std::vector<ExplosionRastro> todosLosRastros;

    for (const auto &bomba : em.getEntitiesByType(EntityType::BOMBA))
    {
        const auto &bombaComp = em.bombs.get(bomba.bomb_key);
        todosLosRastros.insert(todosLosRastros.end(), bombaComp.explosionRastros.begin(), bombaComp.explosionRastros.end());
    }

    return todosLosRastros;
}



void FisicaSystem::saveIaSystem(IASystem &iaSystem)
{
    explosionController.saveIaSystem(iaSystem);
}

/*
bool FisicaSystem::isOnTileEnemy(float position, float tileSize, float velocity) {
    int tileIndex = static_cast<int>(position / tileSize);
    float exactTilePosition = tileIndex * tileSize;
    return std::abs(position - exactTilePosition) <= velocity; // Permitir un margen pequeño
}

// Actualiza la posición del NPC basándose en las velocidades
void FisicaSystem::moverNPC(EntityManager &em)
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
    // //std::cout<<"Estoy en la pos "<<fisica.tileX<<", "<<fisica.tileZ<<"\n";
        }        
    }
}
*/