#pragma once

#include "../utils/miVector3.h"
#include "../utils/miVector2.h"


/**
 * @brief Representa un BoundingBox (caja delimitadora) en 3D.
 *
 * Define las coordenadas mínimas y máximas que encierran un objeto en el espacio tridimensional.
 */
struct BoundingBOX
{
    MiVector3 min; ///< Coordenadas mínimas del BoundingBox.
    MiVector3 max; ///< Coordenadas máximas del BoundingBox.
};

// struct BoundingCIRCLE
// {
//     MiVector2 center;
//     float radius;
// };


/**
 * @brief Componente de física.
 *
 * Este componente se utiliza para representar la posición, velocidad, aceleración y otros
 * aspectos físicos de una entidad, incluyendo la gestión de colisiones y propiedades relacionadas
 * con bombas.
 */
struct fisicaComponent
{
    float x{}, y{}, z{};         ///< Posición actual en el espacio tridimensional.
    float nextX{x}, nextY{y}, nextZ{z}; ///< Posición futura.
    int tileX{static_cast<int>(x / 2)}; ///< Coordenada de la cuadrícula en X.
    int tileZ{static_cast<int>(z / 2)}; ///< Coordenada de la cuadrícula en Z.
    float prev_tileX{}, prev_tileY{}, prev_tileZ{}; ///< Posición anterior, útil para detectar cambios o aplicar lógica de movimiento.
    float vx{0.0f}, vy{}, vz{0.0f};  ///< Velocidad en los ejes X, Y y Z.
    float ax{0.01f}, az{0.01f};    ///< Aceleración en los ejes X y Z (Y suele ser constante o controlada por gravedad).
    float maxSpeed{0.12f};            ///< Velocidad máxima permitida.
    float delay{0.5f};               ///< Tiempo de retraso entre ciertas acciones, como colocar bombas.
    float vida{200};                 ///< Vida de la entidad (puede decrecer con daño o tiempo).
    int range{3};                  ///< Rango de explosión de las bombas colocadas por la entidad.
    int maxBombs{3};               ///< Máximo de bombas que la entidad puede colocar simultáneamente.
    bool encimaBomba{false};       ///< Indica si la entidad se encuentra sobre una bomba.
    bool chocadoConBomba{false};    ///< Indica si la entidad está chocando con una bomba.



    bool esFantasma{false};        ///< Indica si la entidad se comporta como un "fantasma" (sin colisiones, por ejemplo).
    bool cargaCompletada{false};   ///< Indica si la carga de algún recurso ha finalizado.
    float tiempoCarga{0.0f};       ///< Tiempo acumulado en la carga.
    bool estuneo{false};           ///< Indica si la entidad ha usado el estunear.
    bool esta_estuneado {false};
    float tiempoEstuneado {0.0f};
    float invulnerabilidad{0.0f};   ///< Tiempo de invulnerabilidad tras recibir daño.
    bool moverArriba{false};
    bool moverAbajo{false};
    bool moverDerecha{false};
    bool moverIzquierda{false};
    // BoundingCIRCLE boundingCircle{
    //     {x, z},
    //     1.0f,
    // };

    bool estaMuerto{false};        ///< Indica si la entidad está muerta.
    float respawn{3.0f};           ///< Tiempo de respawn en segundos.
    float respawnX{x}, respawnY{y}, respawnZ{z}; ///< Posición de respawn.

    bool gana{};

    bool chocaX{false};            ///< Indica colisión en el eje X.
    bool chocaZ{false};            ///< Indica colisión en el eje Z.

    bool canPushBombs{false};      ///< Indica si la entidad puede empujar bombas.

    int rondasGanadas{0};           ///< Contador de rondas ganadas por la entidad.

    MiVector3 size{2.0f, 2.0f, 2.0f}; ///< Tamaño del objeto en el espacio tridimensional.
    BoundingBOX boundingBox;          ///< Caja delimitadora para detectar colisiones.
    BoundingBOX siguienteBB;          ///< Caja delimitadora para la posición futura.

    /**
     * @brief Actualiza el BoundingBox.
     *
     * Calcula y actualiza las coordenadas mínimas y máximas del boundingBox,
     * reduciendo su tamaño en función de un factor para ajustarlo a la entidad.
     */
    void updateBoundingBox()
    {
        float reduccion = 0.9f; // Escala para reducir el tamaño de la caja respecto a la entidad.
        boundingBox.min = {x - (size.x * reduccion) / 2.0f,
                           y - (size.y * reduccion) / 2.0f,
                           z - (size.z * reduccion) / 2.0f};
        boundingBox.max = {x + (size.x * reduccion) / 2.0f,
                           y + (size.y * reduccion) / 2.0f,
                           z + (size.z * reduccion) / 2.0f};
    }

    /**
     * @brief Actualiza el siguiente BoundingBox.
     *
     * Calcula y actualiza las coordenadas mínimas y máximas de la siguienteBB,
     * basándose en las posiciones futuras (nextX, nextY, nextZ) de la entidad.
     */
    void updateSiguienteBB()
    {
        float reduccion = 0.9f; // Escala para reducir el tamaño de la caja respecto a la entidad.
        siguienteBB.min = {nextX - (size.x * reduccion) / 2.0f,
                           nextY - (size.y * reduccion) / 2.0f,
                           nextZ - (size.z * reduccion) / 2.0f};
        siguienteBB.max = {nextX + (size.x * reduccion) / 2.0f,
                           nextY + (size.y * reduccion) / 2.0f,
                           nextZ + (size.z * reduccion) / 2.0f};
    }

    // void updateBoundingCircle()
    // {
    //     boundingCircle.center.x = x;
    //     boundingCircle.center.y = z;
    // }
};
