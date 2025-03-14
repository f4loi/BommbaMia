#pragma once
#include <vector>

/**
 * @brief Enumeración de tipos de power-up.
 *
 * Define los diferentes tipos de power-ups disponibles en el juego, que
 * otorgan ventajas como incrementar el rango de explosión, la velocidad,
 * o permitir empujar bombas.
 */
enum class PowerUpType
{
    BOMB_UP = 10,   ///< Incrementa el número máximo de bombas que se pueden colocar.
    BOMB_DOWN,      ///< Reduce el número máximo de bombas.
    EXP_RANGE_UP,   ///< Incrementa el rango de explosión.
    EXP_RANGE_DOWN, ///< Reduce el rango de explosión.
    EXP_RANGE_MAX,  ///< Establece el rango de explosión al máximo permitido.
    SPEED_UP,       ///< Incrementa la velocidad máxima.
    SPEED_DOWN,     ///< Reduce la velocidad máxima.
    PUSH_BOMB       ///< Permite empujar bombas.
};

/**
 * @brief Componente de power-up.
 *
 * Representa un power-up activo en el juego. Este componente almacena
 * el tipo de power-up y una lista de power-ups recogidos por la entidad.
 */
struct powerUpComponent
{
    PowerUpType type;  ///< Tipo de power-up activo.
    
    std::vector<PowerUpType> collectedPowerUps;  ///< Lista de power-ups recogidos.
};
