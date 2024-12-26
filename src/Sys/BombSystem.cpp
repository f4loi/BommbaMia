#include "BombSystem.h"
#include "raylib.h"
#include <cmath>
#include <iostream>
#include "../utils/miColor.h"

void BombSystem::crearBomba(const Entity &jugador, EntityManager &em)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    auto &bombComp = em.bombs.get(jugador.bomb_key);

    if (bombComp.bombsPlaced < bombComp.maxBombs)
    {
        Entity &bomba = em.createEntity(EntityType::BOMBA);

        const float tileSize = 2.0f;

        float bombaX = round(fisica.x / tileSize) * tileSize;
        float bombaZ = round(fisica.z / tileSize) * tileSize;

        fisicaComponent fisicaBomba{bombaX, fisica.y, bombaZ};
        MiColor colorPersonalizado(230, 41, 55, 255);
        renderComponent renderBomba{1.0f, colorPersonalizado};
        powerUpComponent powerBloque{};
        soundComponent soundBomba{
            "event:/Gameplay/Explosion", // Ruta del evento
            false,                       // No reproducir inmediatamente
            false,                       // No en bucle
            false,                       // No está reproduciendo todavía
            1.0f                         // Volumen predeterminado
        };

        bombComp.expRange = bombComp.expRange; // Copia el rango del jugador
        bombComp.ownerId = jugador.id;
        bombComp.lifetime = 3.0f; // La bomba se auto-destruye en 3 segundos

        em.createEntityComponents(bomba, fisicaBomba, renderBomba, powerBloque, soundBomba);

        bombComp.bombsPlaced++;
    }
}


void BombSystem::updateBombs(EntityManager &em, AudioSystem &audioSystem, float deltaTime)
{
    std::vector<int> bombsToRemove;
    auto bombs = em.getEntitiesByType(EntityType::BOMBA);

    for (auto &b : bombs) {
        auto &fisica = em.fisicas.get(b.fisica_key);
        auto &sound = em.sounds.get(b.sound_key);
        auto &bombComp = em.bombs.get(b.bomb_key);

        // Lógica de lifetime
        if (!bombComp.isExploding) {
            bombComp.lifetime -= deltaTime;
            if (bombComp.lifetime <= 0.0f) {
                bombComp.isExploding = true;
                audioSystem.playEvent(sound.eventPath);
                bombComp.lifetime = bombComp.explosionDuration;
            }
        } else {
            // Bomba ya explotando
            bombComp.lifetime -= deltaTime;
            if (bombComp.lifetime <= 0.0f) {
                bombsToRemove.push_back(b.id);
            }
        }
    }

    removeBombs(em, bombsToRemove);
}

void BombSystem::removeBombs(EntityManager &em, const std::vector<int> &ids)
{
    for (int id : ids) {
        em.eraseEntity(id);
    }
}
