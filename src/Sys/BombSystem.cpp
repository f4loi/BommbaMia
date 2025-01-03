#include "BombSystem.h"
#include "raylib.h"
#include <cmath>
#include <iostream>
#include "../utils/miColor.h"
#include "../utils/Const.h"

void BombSystem::crearBomba(const Entity &jugador, EntityManager &em)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    auto &bombComp = em.bombs.get(jugador.bomb_key);

    if (bombComp.bombsPlaced < bombComp.maxBombs)
    {
        Entity &bomba = em.createEntity(EntityType::BOMBA);
        int bombaX = (std::round(fisica.tileX + static_cast<float>(fisica.porcentajex) / 100.0f));
        int bombaZ = (std::round(fisica.tileZ + static_cast<float>(fisica.porcentajez) / 100.0f));

        fisicaComponent fisicaBomba{bombaX, bombaZ};
        MiColor colorPersonalizado(230, 41, 55, 255);
        renderComponent renderBomba{sizeBomba, colorPersonalizado};
        powerUpComponent powerBloque{};
        soundComponent soundBomba{
            "event:/Gameplay/Explosion", // Ruta del evento
            false,                       // No reproducir inmediatamente
            false,                       // No en bucle
            false,                       // No está reproduciendo todavía
            1.0f                         // Volumen predeterminado
        };
        bombaComponent bombaCMP{false, explosionDuration, fisica.range, fisica.maxBombs, bombsPlaced, jugador.id, lifetime, false};

        em.createEntityComponents(bomba, fisicaBomba, renderBomba, powerBloque, soundBomba, bombaCMP);

        bombComp.bombsPlaced++;
    }
}

void BombSystem::updateBombs(EntityManager &em, AudioSystem &audioSystem, float deltaTime)
{
    std::vector<int> bombsToRemove;
    auto bombs = em.getEntitiesByType(EntityType::BOMBA);

    for (auto &b : bombs)
    {
        auto &fisica = em.fisicas.get(b.fisica_key);
        auto &sound = em.sounds.get(b.sound_key);
        auto &bombComp = em.bombs.get(b.bomb_key);

        // Lógica de lifetime
        if (!bombComp.isExploding)
        {
            bombComp.lifetime -= deltaTime;
            if (bombComp.lifetime <= 0.0f)
            {
                bombComp.isExploding = true;
                audioSystem.playEvent(sound.eventPath);
                bombComp.lifetime = bombComp.explosionDuration;
            }
        }
        else
        {
            // Bomba ya explotando
            bombComp.lifetime -= deltaTime;
            if (bombComp.lifetime <= 0.0f)
            {
                bombsToRemove.push_back(b.id);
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
