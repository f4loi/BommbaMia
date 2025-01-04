#pragma once

#include <raylib.h>
#include "../utils/miVector3.h"

/*------------------ COMPONENTES DE FÍSICA ------------------
 * Este componente se utiliza para representar la posición, velocidad, aceleración,
 * y otros aspectos físicos de una entidad. También incluye información sobre bombas
 * y colisiones.
 */

struct BoundingBOX
{
    MiVector3 min; // Coordenadas mínimas del BoundingBox
    MiVector3 max; // Coordenadas máximas del BoundingBox
};

struct fisicaComponent
{
    int tileX{}, tileZ{};
    // Posición actual en el mapa de tiles
    // float x{}, y{}, z{};                // Posición actual en el espacio tridimensional
    float prev_tileX{}, prev_tileY{}, prev_tileZ{}; // Posición anterior, útil para detectar cambios o aplicar lógica de movimiento
    float vx{0.15f}, vy{}, vz{0.15f}; // Velocidad en los ejes X, Y y Z
    float ax{0.0f}, az{0.0f};         // Aceleración en los ejes X y Z (Y suele ser constante o controlada por gravedad)
    float maxSpeed{0.2f};             // Velocidad máxima permitida
    float delay{0.5f};                // Tiempo de retraso entre ciertas acciones, como colocar bombas
    float vida{200};                  // Vida de la entidad (puede decrecer con daño o tiempo)
    int range{3};                     // Rango de explosión de las bombas colocadas por la entidad
    int maxBombs{3};
    int porcentajex{0};
    int porcentajez{0};

    bool canPushBombs{false}; // Indica si la entidad puede empujar bombas

    MiVector3 size{2.0f, 2.0f, 2.0f}; // Tamaño del objeto en el espacio tridimensional
    BoundingBOX boundingBox;          // Caja delimitadora para detectar colisiones

    void updateBoundingBox()
    {
        float reduccion = 0.90f; // Escala para reducir el tamaño de la caja respecto a la entidad
        boundingBox.min = {tileX*2 - (size.x * reduccion) / 2.0f,
                           0- (size.y * reduccion) / 2.0f,
                           tileZ*2 - (size.z * reduccion) / 2.0f};
        boundingBox.max = {tileX*2 + (size.x * reduccion) / 2.0f,
                           0 + (size.y * reduccion) / 2.0f,
                           tileZ*2 + (size.z * reduccion) / 2.0f};
    }
};
