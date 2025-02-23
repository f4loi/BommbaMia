#include "BombSystem.h"
#include <cmath>
#include <iostream>
#include "../utils/miColor.h"
#include "../utils/Const.h"

void BombSystem::crearBomba(const Entity &jugador, EntityManager &em, MapSystem &mapSystem)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    auto &bombComp = em.bombs.get(jugador.bomb_key);

    if (bombComp.bombsPlaced < bombComp.maxBombs)
    {

         // Verificar si la posición está disponible en el mapa
        if (mapSystem.getTile(fisica.x / tileSize, fisica.z / tileSize) == 1)
        {
            // La posición está ocupada, no se crea la bomba
            return;
        }

        Entity &bomba = em.createEntity(EntityType::BOMBA);
        float bombaX = round(fisica.x / tileSize) * tileSize;
        float bombaZ = round(fisica.z / tileSize) * tileSize;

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
        bombaComponent bombaCMP{false, explosionDuration, bombComp.expRange, fisica.maxBombs, bombsPlaced, jugador.id, lifetime, false};
        iaComponent bombatieneBT{false};

        em.createEntityComponents(bomba, fisicaBomba, renderBomba, powerBloque, soundBomba, bombaCMP, bombatieneBT);

        bombComp.bombsPlaced++;
        mapSystem.setTile(fisica.x/2, fisica.z/2, BOMBA); // Bloque con bomba
    }
}


void BombSystem::updateBombs(EntityManager &em, AlmondSE *soundEngine, float deltaTime, MapSystem &mapSystem)
{
    std::vector<int> bombsToRemove;
    auto bombs = em.getEntitiesByType(EntityType::BOMBA);

    for (auto &b : bombs)
    {
        auto &fisica = em.fisicas.get(b.fisica_key);
        auto &soundComp = em.sounds.get(b.sound_key);
        auto &bombComp = em.bombs.get(b.bomb_key);

        if(bombComp.empujada){
            // Mover la bomba a la nueva posición
            if(bombComp.TX < fisica.tileX){
                fisica.x -= 0.2f;
            }else if(bombComp.TX > fisica.tileX){
                fisica.x += 0.2f;
            }
            if(bombComp.TZ < fisica.tileZ){
                fisica.z -= 0.2f;
            }else if(bombComp.TZ > fisica.tileZ){
                fisica.z += 0.2f;
            }

            if(bombComp.TX == fisica.tileX && bombComp.TZ == fisica.tileZ){
                bombComp.empujada = false;
                fisica.tileX = (int)(round(fisica.x / 2));
                fisica.tileZ = (int)(round(fisica.z / 2));
                fisica.x = fisica.tileX*2;
                fisica.z = fisica.tileZ*2;
            }

            fisica.tileX = (int)(round(fisica.x / 2));
            fisica.tileZ = (int)(round(fisica.z / 2));
        }

        if(!bombComp.empujada){ //mientras se empuja no explota
        // Lógica de lifetime
        if (!bombComp.isExploding)
        {
            bombComp.lifetime -= deltaTime;
            if (bombComp.lifetime <= 0.0f)
            {
                bombComp.isExploding = true;

                // Reproducir sonido de explosión
                soundEngine->playSound(em, b);

                bombComp.lifetime = bombComp.explosionDuration;
            }
        }
        else
        {
            // Bomba ya explotando
            bombComp.explosionDuration -= deltaTime;
            if (bombComp.explosionDuration <= 0.0f)
            {
                bombsToRemove.push_back(b.id);
                mapSystem.setTile(fisica.x/2, fisica.z/2, 0); // Bloque vacío
                mapSystem.setTileColor(fisica.x/2, fisica.z/2, bombComp.ownerId+1);
            }
        }
    }
    }
    
    removeBombs(em, bombsToRemove);
}

void BombSystem::removeBombs(EntityManager &em, const std::vector<int> &ids)
{
    for (int id : ids)
    {
        em.eraseEntity(id);
    }
}
