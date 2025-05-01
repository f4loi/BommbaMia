#include "BombSystem.h"
#include <cmath>
#include <iostream>
#include "../utils/miColor.h"
#include "../utils/Const.h"


void BombSystem::crearBomba(const Entity &jugador, EntityManager &em, MapSystem &mapSystem){
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    auto &bombComp = em.bombs.get(jugador.bomb_key);

    if (bombComp.bombsPlaced < bombComp.maxBombs){
        //pasar la posicion a coordendadas del grid
        int gridX = static_cast<int>(round(fisica.x / tileSize));
        int gridZ = static_cast<int>(round(fisica.z / tileSize));

        //si la celda esta ocupada
        if (mapSystem.getTile(gridX, gridZ) == 1){
            buscarTileLibre(fisica, mapSystem);
        }

        //recalcular las coordenadas del grid con la posición actualizada
        gridX = static_cast<int>(round(fisica.x / tileSize));
        gridZ = static_cast<int>(round(fisica.z / tileSize));
        float bombaX = gridX * tileSize;
        float bombaZ = gridZ * tileSize;

        Entity &bomba = em.createEntity(EntityType::BOMBA);
        fisicaComponent fisicaBomba{bombaX, TileY, bombaZ};
        MiColor colorPersonalizado(230, 41, 55, 255);
        renderComponent renderBomba{sizeBomba, colorPersonalizado};
        powerUpComponent powerBloque{};
        soundComponent soundBomba{
            "event:/Efectos/Explosion", // Ruta del evento
            false,                       // No reproducir inmediatamente
            false,                       // No en bucle
            false,                       // No está reproduciendo todavía
            1.0f                         // Volumen predeterminado
        };
        bombaComponent bombaCMP{false, explosionDuration, bombComp.expRange, fisica.maxBombs, bombComp.bombsPlaced, jugador.id, lifetime, false};
        iaComponent bombatieneBT{false};

        em.createEntityComponents(bomba, fisicaBomba, renderBomba, powerBloque, soundBomba, bombaCMP, bombatieneBT);

        bombComp.bombsPlaced++;
        // Actualizar el mapa con las coordenadas de la celda donde se coloca la bomba
        iaSystemPtr->getGrafo().actualizarZonaInfluencia(gridZ,gridX,mapSystem.getMap(), true);
        mapSystem.setTile(gridX, gridZ, BOMBA);
    }
}



void BombSystem::updateBombs(EntityManager &em, AlmondSE *soundEngine, float deltaTime, MapSystem &mapSystem){
    std::vector<int> bombsToRemove;
    auto bombs = em.getEntitiesByType(EntityType::BOMBA);

    for (auto &b : bombs){
        auto &fisica = em.fisicas.get(b.fisica_key);
        auto &soundComp = em.sounds.get(b.sound_key);
        auto &bombComp = em.bombs.get(b.bomb_key);

        // Lógica de lifetime
        if (!bombComp.isExploding){
            bombComp.lifetime -= deltaTime;
            if (bombComp.lifetime <= 0.0f){
                bombComp.isExploding = true;

                // Reproducir sonido de explosión
                soundEngine->playSound(em, b);

                bombComp.lifetime = bombComp.explosionDuration;
            }
        }
        else{
            // Bomba ya explotando
            bombComp.explosionDuration -= deltaTime;
            if (bombComp.explosionDuration <= 0.0f){
                bombsToRemove.push_back(b.id);
                iaSystemPtr->getGrafo().actualizarZonaInfluencia(fisica.z/2,fisica.x/2,mapSystem.getMap(), false);
                mapSystem.setTile(fisica.x/2, fisica.z/2, 0); // Bloque vacío
                mapSystem.setTileColor(fisica.x/2, fisica.z/2, bombComp.ownerId+1);
            }
        }
    }
    
    removeBombs(em, bombsToRemove);
}

void BombSystem::removeBombs(EntityManager &em, const std::vector<int> &ids){
    for (int id : ids)
    {
        em.eraseEntity(id);
    }
}


void BombSystem::buscarTileLibre(fisicaComponent &fisica, MapSystem &mapSystem)
{
    int gridX = static_cast<int>(round(fisica.x / tileSize));
    int gridZ = static_cast<int>(round(fisica.z / tileSize));
    bool encontrado = false;
    int radioBusqueda = 1;

    while (!encontrado){
        for (int dx = -radioBusqueda; dx <= radioBusqueda; dx++){
            for (int dz = -radioBusqueda; dz <= radioBusqueda; dz++){
                int candidatoX = gridX + dx;
                int candidatoZ = gridZ + dz;
                if (mapSystem.getTile(candidatoX, candidatoZ) != 1)
                {
                    // Actualizar la posición a la celda libre encontrada
                    fisica.x = candidatoX * tileSize;
                    fisica.z = candidatoZ * tileSize;
                    encontrado = true;
                    break;
                }
            }
            if (encontrado)
                break;
        }
        radioBusqueda++;
    }
}