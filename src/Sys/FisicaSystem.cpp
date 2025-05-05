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
#include "InputSystem.h"


FisicaSystem::FisicaSystem() : collisionController(), movementController(), explosionController() {}

void FisicaSystem::init(EntityManager &em, MapSystem &mapSystem){
    // this->players = em.getEntitiesByTypePunteros(EntityType::PLAYER);

    this->mapSystem = &mapSystem;
}


void FisicaSystem::update(EntityManager &em, InputSystem &inputSystem, GameplaySystem &gameplaySystem, std::vector<Entity>& players){

    for(Entity& player : players){
        fisicaComponent &fisicaPlayer = em.fisicas.get(player.fisica_key);
        inputSystem.actualizarInputMap(player);
        const auto &inputMap = inputSystem.getInputMap(player);
        if(!fisicaPlayer.esFantasma){
            // mover al player
            movementController.moverEntityPorTeclado(player, inputMap, em, collisionController, *mapSystem);
        }
        else{
            movementController.moverFoco(inputMap, em, collisionController, *mapSystem);
            comprobarColisionEstuneo(em, player);
        }
    }
    //mover el npc
    movementController.moverNPC(em);

    //Maneja las colisiones del personaje
    collisionController.recogerPowerUp(em, gameplaySystem, *mapSystem);
    //Maneja las explosiones de la bomba
    explosionController.bombaBloqueRompible(em, *mapSystem);
    explosionController.collisionPersonajeRastroExplosion(em, *mapSystem);

    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
    //float tiempo = GetFrameTime(); //////////////////////////////////////
    //float tiempo = motorRaylib.getMotorDeJuego().getTiempoAcumulado();
    float tiempo = motorRaylib.getFixedDeltaTime();
    actualizarEstuneo(em, tiempo); //////////////////////////////////////

    explosionController.actualizarExplosionRastro(tiempo, em, *mapSystem);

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
    INPUT: MapSystem &mapSystem
    OUTPUT: std::vector<MiVector3> (vector con las posiciones de los cubos)
*/
std::vector<MiVector3> FisicaSystem::getPosicionesCubos(MapSystem &mapSystem){
    const auto &mapMatrix = mapSystem.getMap();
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
std::vector<MiVector3> FisicaSystem::getGridCoordinates(){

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
    collisionController.saveIaSystem(iaSystem);
}
