#pragma once
#include <vector>

/* ------------------ COMPONENTES DE POWER-UPS ------------------
 * Este componente representa un power-up, que son objetos que el jugador
 * puede recoger para obtener ventajas como aumentar el rango de explosión
 * o incrementar la velocidad.
 */

enum class PowerUpType
{
    BOMB_UP = 10,   // Incrementa el número máximo de bombas que se pueden colocar
    BOMB_DOWN,      // Reduce el número máximo de bombas
    EXP_RANGE_UP,   // Incrementa el rango de explosión
    EXP_RANGE_DOWN, // Reduce el rango de explosión
    EXP_RANGE_MAX,  // Establece el rango de explosión al máximo permitido
    SPEED_UP,       // Incrementa la velocidad máxima
    SPEED_DOWN,     // Reduce la velocidad máxima
    PUSH_BOMB       // Permite empujar bombas
};

// Este componente define un power-up activo en el juego
struct powerUpComponent
{
    PowerUpType type; // Tipo de power-up

    std::vector<PowerUpType> collectedPowerUps;
};
