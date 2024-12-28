#include "GameplaySystem.h"
#include <algorithm>
#include <iostream>
#include <random> // Para std::random_device y std::mt19937

void GameplaySystem::aplicarPowerUp(Entity &jugador, PowerUpType tipo)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    auto &bombComp = em.bombs.get(jugador.bomb_key);

    switch (tipo)
    {
    case PowerUpType::BOMB_UP:
        bombComp.maxBombs += 1;
        break;
    case PowerUpType::BOMB_DOWN:
        if (bombComp.maxBombs > 0)
            bombComp.maxBombs -= 1;
        break;
    case PowerUpType::EXP_RANGE_UP:
        if (bombComp.expRange < 9)
            bombComp.expRange += 1;
        break;
    case PowerUpType::EXP_RANGE_DOWN:
        if (bombComp.expRange > 0)
            bombComp.expRange -= 1;
        break;
    case PowerUpType::EXP_RANGE_MAX:
        bombComp.expRange = 9;
        break;
    case PowerUpType::SPEED_UP:
        fisica.maxSpeed += 0.1f;
        break;
    case PowerUpType::SPEED_DOWN:
        if (fisica.maxSpeed > 1.0f)
            fisica.maxSpeed -= 0.1f;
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
                fisica.vida -= 1.0f;
            }
        } else {
            fisica.vida = std::min(fisica.vida + 1.0f, 200.0f);
        }

        fisica.prev_x = fisica.x;
        fisica.prev_z = fisica.z; });
}

#include <vector>
#include <algorithm> // Para std::shuffle
#include <random>    // Para std::random_device y std::mt19937

void GameplaySystem::rellenarBloquesDestruibles(MapSystem &mapSystem, float porcentaje)
{
    int filas = mapSystem.getHeight();    // Altura del mapa
    int columnas = mapSystem.getWidth(); // Ancho del mapa

    // Recopilar todas las celdas vacías (0) que no sean esquinas (9)
    std::vector<std::pair<int, int>> celdasVacias;
    for (int y = 0; y < filas; y++)
    {
        for (int x = 0; x < columnas; x++)
        {
            if (mapSystem.getTile(x, y) == 0) // Si la celda está vacía y no es esquina
            {
                celdasVacias.emplace_back(x, y);
            }
        }
    }

    // Calcular el número de bloques destruibles a colocar
    int totalCeldas = celdasVacias.size();
    int bloquesDestruibles = static_cast<int>(totalCeldas * porcentaje);

    // Mezclar las celdas vacías para obtener posiciones aleatorias
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(celdasVacias.begin(), celdasVacias.end(), gen);

    // Colocar los bloques destruibles
    for (int i = 0; i < bloquesDestruibles && i < totalCeldas; i++)
    {
        int x = celdasVacias[i].first;
        int y = celdasVacias[i].second;
        mapSystem.setTile(x, y, 2); // 2 representa un bloque destruible
    }
}

