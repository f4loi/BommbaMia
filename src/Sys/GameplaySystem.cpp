#include "GameplaySystem.h"
#include <algorithm>
#include <iostream>
#include <random> // Para std::random_device y std::mt19937
#include "../utils/Const.h"

/*
    Lista de power-ups:
    - BOMB_UP
    - BOMB_DOWN
    - EXP_RANGE_UP
    - EXP_RANGE_DOWN
    - EXP_RANGE_MAX
    - SPEED_UP
    - SPEED_DOWN
    - PUSH_BOMB
*/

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
        fisica.vx += 0.1f;
        fisica.vz += 0.1f;
        break;
    case PowerUpType::SPEED_DOWN:
        if (fisica.vx > 1.0f && fisica.vz > 1.0f)
        {
            fisica.vx -= 0.1f;
            fisica.vz -= 0.1f;
        }
        break;
    case PowerUpType::PUSH_BOMB:
        fisica.canPushBombs = true;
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

        if (fisica.x  == fisica.prev_tileX && fisica.z == fisica.prev_tileZ) {
            if (fisica.vida > 0.0f) {
                fisica.vida -= 1.0f;
            }
        } else {
            fisica.vida = std::min(fisica.vida + 1.0f, 200.0f);
        }

        fisica.prev_tileX = fisica.x ;
        fisica.prev_tileZ = fisica.z; });
}

void GameplaySystem::rellenarBloquesDestruibles(MapSystem &mapSystem, float porcentaje)
{
    int filas = mapSystem.getHeight();
    int columnas = mapSystem.getWidth();

    // Lista predefinida de power-ups
    std::vector<PowerUpType> listaPowerUps = {
        // 9 BOMB_UP
        PowerUpType::BOMB_UP, PowerUpType::BOMB_UP, PowerUpType::BOMB_UP,
        PowerUpType::BOMB_UP, PowerUpType::BOMB_UP, PowerUpType::BOMB_UP,

        // 9 BOMB_DOWN
        PowerUpType::BOMB_DOWN, PowerUpType::BOMB_DOWN, PowerUpType::BOMB_DOWN,
        PowerUpType::BOMB_DOWN, PowerUpType::BOMB_DOWN, PowerUpType::BOMB_DOWN,

        // 6 EXP_RANGE_UP
        PowerUpType::EXP_RANGE_UP, PowerUpType::EXP_RANGE_UP, PowerUpType::EXP_RANGE_UP,
        PowerUpType::EXP_RANGE_UP,

        // 6 EXP_RANGE_DOWN
        PowerUpType::EXP_RANGE_DOWN, PowerUpType::EXP_RANGE_DOWN, PowerUpType::EXP_RANGE_DOWN,
        PowerUpType::EXP_RANGE_DOWN,

        // 4 SPEED_UP
        // PowerUpType::SPEED_UP, PowerUpType::SPEED_UP, PowerUpType::SPEED_UP, PowerUpType::SPEED_UP,

        // 4 SPEED_DOWN
        PowerUpType::SPEED_DOWN, PowerUpType::SPEED_DOWN, PowerUpType::SPEED_DOWN, PowerUpType::SPEED_DOWN,

        // 2 PUSH_BOMB
        PowerUpType::PUSH_BOMB, PowerUpType::PUSH_BOMB,

        // 1 EXP_RANGE_MAX
        PowerUpType::EXP_RANGE_MAX};

    // Mezclar la lista de power-ups
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(listaPowerUps.begin(), listaPowerUps.end(), gen);

    // Recopilar celdas vacías
    std::vector<std::pair<int, int>> celdasVacias;
    for (int y = 0; y < filas; y++)
    {
        for (int x = 0; x < columnas; x++)
        {
            if (mapSystem.getTile(x, y) == 0)
            {
                celdasVacias.emplace_back(x, y);
            }
        }
    }

    // Calcular el número de bloques destruibles
    int totalCeldas = celdasVacias.size();
    int bloquesDestruibles = static_cast<int>(totalCeldas * porcentaje);

    std::shuffle(celdasVacias.begin(), celdasVacias.end(), gen);

    // Colocar bloques destruibles con o sin power-ups
    for (int i = 0; i < bloquesDestruibles && i < totalCeldas; i++)
    {
        int x = celdasVacias[i].first;
        int y = celdasVacias[i].second;

        if (!listaPowerUps.empty())
        {
            PowerUpType powerUp = listaPowerUps.back();
            listaPowerUps.pop_back();
            mapSystem.setTile(x, y, POWERUP + static_cast<int>(powerUp)); // Representa bloque destruible con power-up
        }
        else
        {
            mapSystem.setTile(x, y, DESTRUIBLE); // Solo bloque destruible
        }
    }
}

void GameplaySystem::recolocarPowerUps(MapSystem &mapSystem, std::vector<PowerUpType> collectedPowerUps)
{

    std::vector<std::pair<int, int>> celdasVacias;
    for (int y = 0; y < mapSystem.getHeight(); y++)
    {
        for (int x = 0; x < mapSystem.getWidth(); x++)
        {
            if (mapSystem.getTile(x, y) == 0)
            {
                celdasVacias.emplace_back(x, y);
            }
        }
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(celdasVacias.begin(), celdasVacias.end(), gen);

    for (auto powerUp : collectedPowerUps)
    {
        if (celdasVacias.empty())
        {
            break;
        }

        int x = celdasVacias.back().first;
        int y = celdasVacias.back().second;
        celdasVacias.pop_back();

        mapSystem.setTile(x, y, static_cast<int>(powerUp));
    }
}

void GameplaySystem::setRondas(int rondas)
{
    if (rondas > 0 && rondas <= 5)
    {
        rondasTotales = rondas;
    }
}

int GameplaySystem::determinarGanadorNPC(int rondasNPC)
{
    int ganadorID = 0;

    auto NPCs = em.getEntitiesByType(EntityType::NPC);

    for (auto &npc : NPCs)
    {

        if (rondasNPC == rondasTotales)
        {
            ganadorID = npc.getId();
            break;
        }
    }
    return ganadorID;
}

/*
        Método: aplicarModoFantasma
        -------------------
        Vuelve a la entidad pasada a su modo fantasma
        INPUTS:

entitymanager para acceder a los componentes
entidad: la entidad que se vuelve fantasma, ya sea un jugador o un npc*/
void GameplaySystem::aplicarModoFantasma(EntityManager &em, Entity &entidad)
{
    auto &fisica = em.fisicas.get(entidad.fisica_key);

    if (fisica.esFantasma == false)
    {
        auto &render = em.renders.get(entidad.render_key);
        render.color.r = 253;
        render.color.g = 249;
        render.color.b = 0;
        render.color.a = 127;

        // les bajo la velocidad, la inicial es 0.15f
        fisica.vx = 0.05f;
        fisica.vz = 0.05f;
    }
}

/*
        Método: aplicarModoFantasmaNPC
        -------------------
        Vuelve a la entidad pasada a su modo fantasma no modifica velocidad
        INPUTS:

entitymanager para acceder a los componentes
entidad: la entidad que se vuelve fantasma, ya sea un jugador o un npc*/
void GameplaySystem::aplicarModoFantasmaNPC(EntityManager &em, Entity &entidad)
{
    auto &fisica = em.fisicas.get(entidad.fisica_key);

    if (fisica.esFantasma == false)
    {
        auto &render = em.renders.get(entidad.render_key);
        render.color.r = 253;
        render.color.g = 249;
        render.color.b = 0;
        render.color.a = 127;
    }
}
