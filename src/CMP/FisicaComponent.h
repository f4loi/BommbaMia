#pragma once

#include <raylib.h>
#include "../utils/miVector3.h"
#include "../utils/miVector2.h"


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

// struct BoundingCIRCLE
// {
//     MiVector2 center;
//     float radius;
// };

struct fisicaComponent
{
    float x{}, y{}, z{}; // Posición actual en el espacio tridimensional
    float nextX{x}, nextY{y}, nextZ{z};
    int tileX{static_cast<int>(x / 2)};
    int tileZ{static_cast<int>(z / 2)};
    float prev_tileX{}, prev_tileY{}, prev_tileZ{}; // Posición anterior, útil para detectar cambios o aplicar lógica de movimiento
    float vx{0.0f}, vy{}, vz{0.0f};                 // Velocidad en los ejes X, Y y Z
    float ax{0.005f}, az{0.005f};                   // Aceleración en los ejes X y Z (Y suele ser constante o controlada por gravedad)
    float maxSpeed{0.1f};                           // Velocidad máxima permitida
    float delay{0.5f};                              // Tiempo de retraso entre ciertas acciones, como colocar bombas
    float vida{200};                                // Vida de la entidad (puede decrecer con daño o tiempo)
    int range{3};                                   // Rango de explosión de las bombas colocadas por la entidad
    int maxBombs{3};
    bool encimaBomba{false};

    bool esFantasma{false};
    bool cargaCompletada{false};
    float tiempoCarga{0.0f};
    bool estuneo{false};
    bool esta_estuneado {false};
    float tiempoEstuneado {0.0f};
    // BoundingCIRCLE boundingCircle{
    //     {x, z},
    //     1.0f,
    // };

    bool estaMuerto{false};
    float respawn{3.0f};

    bool chocaX{false};
    bool chocaZ{false};


    bool canPushBombs{false}; // Indica si la entidad puede empujar bombas

    MiVector3 size{2.0f, 2.0f, 2.0f}; // Tamaño del objeto en el espacio tridimensional
    BoundingBOX boundingBox;          // Caja delimitadora para detectar colisiones
    BoundingBOX siguienteBB;

    void updateBoundingBox()
    {
        float reduccion = 0.9f; // Escala para reducir el tamaño de la caja respecto a la entidad
        boundingBox.min = {x - (size.x * reduccion) / 2.0f,
                           y - (size.y * reduccion) / 2.0f,
                           z - (size.z * reduccion) / 2.0f};
        boundingBox.max = {x + (size.x * reduccion) / 2.0f,
                           y + (size.y * reduccion) / 2.0f,
                           z + (size.z * reduccion) / 2.0f};
    }

    void updateSiguienteBB()
    {
        float reduccion = 0.9f; // Escala para reducir el tamaño de la caja respecto a la entidad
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
