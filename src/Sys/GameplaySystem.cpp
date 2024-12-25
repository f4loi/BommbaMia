#include "GameplaySystem.h"
#include <algorithm>
#include <iostream>

void GameplaySystem::aplicarPowerUp(Entity &jugador, PowerUpType tipo)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    auto &bombComp = em.bombs.get(jugador.bomb_key);

    switch (tipo) {
    case PowerUpType::BOMB_UP:
        bombComp.maxBombs += 1;
        break;
    case PowerUpType::BOMB_DOWN:
        if (bombComp.maxBombs > 0) bombComp.maxBombs -= 1;
        break;
    case PowerUpType::EXP_RANGE_UP:
        if (bombComp.expRange < 9) bombComp.expRange += 1;
        break;
    case PowerUpType::EXP_RANGE_DOWN:
        if (bombComp.expRange > 0) bombComp.expRange -= 1;
        break;
    case PowerUpType::EXP_RANGE_MAX:
        bombComp.expRange = 9;
        break;
    case PowerUpType::SPEED_UP:
        fisica.maxSpeed += 0.1f;
        break;
    case PowerUpType::SPEED_DOWN:
        if (fisica.maxSpeed > 1.0f) fisica.maxSpeed -= 0.1f;
        break;
    default:
        break;
    }
}

void GameplaySystem::moveOrDie()
{
    em.forEach(EntityType::PLAYER, [this](const Entity &entidad)
    {
        auto &fisica = em.fisicas.get(entidad.fisica_key);

        if (fisica.x == fisica.prev_x && fisica.z == fisica.prev_z) {
            if (fisica.vida > 0.0f) {
                fisica.vida -= 1.0f; // Reducir vida si el jugador no se movió
            }
        } else {
            fisica.vida = std::min(fisica.vida + 1.0f, 200.0f); // Recuperar vida si se movió
        }

        fisica.prev_x = fisica.x;
        fisica.prev_z = fisica.z; // Actualizar posición previa
    });
}
