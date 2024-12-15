#include "mecanicas.h"
#include <cmath> // Para funciones matemáticas
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include "../ECS/entity.h"
#include "../ECS/EntityManager.h"
#include <chrono>

/*
    InputsKeyboared
    ----------------
    Detecta las entradas del teclado y realiza las acciones correspondientes para el jugador.
    INPUTS:
        - em: Referencia al EntityManager.
        - jugador: Referencia a la entidad controlada por el jugador.
    OUTPUTS: Ninguno.
*/
void InputsKeyboared(EntityManager &em, Entity &jugador)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key); // Obtiene el componente físico del jugador.

    // Resetear aceleraciones.
    fisica.ax = 0.0f;
    fisica.az = 0.0f;

    // Controlar el retraso para acciones específicas.
    if (fisica.delay > 0.0f)
    {
        fisica.delay -= GetFrameTime();
    }

    // Detectar entradas del teclado y actualizar aceleraciones.
    if (IsKeyDown(KEY_RIGHT))
        fisica.ax = 0.05f;
    if (IsKeyDown(KEY_LEFT))
        fisica.ax = -0.05f;
    if (IsKeyDown(KEY_UP))
        fisica.az = -0.05f;
    if (IsKeyDown(KEY_DOWN))
        fisica.az = 0.05f;

    // Colocar bomba con la tecla "A".
    if (IsKeyDown(KEY_A) && fisica.delay <= 0.0f)
    {
        creaBomba(jugador, em);
        fisica.delay = 0.5f;
    }

    // Aplicar power-up con la tecla "L".
    if (IsKeyPressed(KEY_L))
    {
        aplicarPowerUp(jugador, PowerUpType::BOMB_UP, em);
    }

    // Mover la entidad.
    move(ControlDeAcceleraccion(fisica), jugador, em);
}

/*
    ControlDeAcceleraccion
    ------------------------
    Controla la aceleración y velocidad del jugador, asegurándose de que se mantengan dentro de un rango válido.
    INPUTS:
        - fisica: Referencia al componente físico del jugador.
    OUTPUTS:
        - Vector3 con las velocidades actualizadas.
*/
Vector3 ControlDeAcceleraccion(fisicaComponent &fisica)
{
    // Actualizar velocidades con las aceleraciones
    fisica.vx = std::clamp(fisica.vx + fisica.ax, -fisica.maxSpeed, fisica.maxSpeed);
    fisica.vz = std::clamp(fisica.vz + fisica.az, -fisica.maxSpeed, fisica.maxSpeed);

    // Aplicar desaceleración si no hay entrada en los ejes
    if (fisica.ax == 0.0f)
        fisica.vx = 0.0f;
    if (fisica.az == 0.0f)
        fisica.vz = 0.0f;

    return {fisica.vx, 0.0f, fisica.vz};
}

/*
    move
    ----
    Actualiza la posición de la entidad en función de un delta de movimiento.
    INPUTS:
        - delta: Vector3 con los desplazamientos en cada eje.
        - jugador: Referencia a la entidad controlada.
        - em: Referencia al EntityManager.
    OUTPUTS: Ninguno.
*/
void move(Vector3 delta, Entity &jugador, EntityManager &em)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);
    fisica.x += delta.x;
    fisica.y += delta.y;
    fisica.z += delta.z;
}

/*
    gameplay
    ---------
    Ejecuta todas las funciones relacionadas con el gameplay, incluyendo entrada del jugador,
    actualización de bombas y gestión del menú de power-ups.
    INPUTS:
        - em: Referencia al EntityManager.
        - seleccionActual: Índice del elemento seleccionado en el menú de power-ups.
        - jugador: Referencia al jugador.
    OUTPUTS: Ninguno.
*/
void gameplay(EntityManager &em, int &seleccionActual, Entity &jugador)
{
    float deltaTime = GetFrameTime();
    auto entities = em.getEntities();

    // Manejar los inputs del jugador
    for (auto &entity : entities)
    {
        if (entity.type == EntityType::PLAYER)
        {
            InputsKeyboared(em, entity);
            gestionarMenuPowerUps(seleccionActual, entity, em);
            break;
        }
    }

    // Actualizar bombas
    std::vector<int> entitiesToRemove;
    for (auto &e : entities)
    {
        if (e.type == EntityType::BOMBA)
        {
            auto &fisica = em.fisicas.get(e.fisica_key);
            if (!fisica.isExploding)
            {
                fisica.lifetime -= deltaTime;
                if (fisica.lifetime <= 0.0f)
                {
                    fisica.isExploding = true;
                    fisica.lifetime = fisica.explosionDuration;
                }
            }
            else
            {
                // Propagar explosiones
                for (auto &other : entities)
                {
                    if (other.type == EntityType::BOMBA && other.id != e.id)
                    {
                        auto &otherFisica = em.fisicas.get(other.fisica_key);
                        if (!otherFisica.isExploding && tocaBomba(fisica, otherFisica))
                        {
                            otherFisica.isExploding = true;
                            otherFisica.lifetime = otherFisica.explosionDuration;
                        }
                    }
                }

                fisica.lifetime -= deltaTime;
                if (fisica.lifetime <= 0.0f)
                {
                    entitiesToRemove.push_back(e.id);
                }
            }
        }
    }

    // Eliminar bombas marcadas para eliminación
    for (int id : entitiesToRemove)
    {
        em.eraseEntity(id);
    }

    // Penalizar al jugador si no se mueve
    MoveOrDie(em);
}

/*
    creaBomba
    ---------
    Crea una bomba si el jugador no ha alcanzado el límite máximo de bombas activas.
    INPUTS:
        - jugador: Referencia a la entidad del jugador.
        - em: Referencia al EntityManager.
    OUTPUTS: Ninguno.
*/
void creaBomba(const Entity &jugador, EntityManager &em)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);

    if (fisica.bombsPlaced < fisica.maxBombs)
    {
        Entity &bomba = em.createEntity(EntityType::BOMBA);

        const float tileSize = 2.0f;

        float bombaX = round(fisica.x / tileSize) * tileSize;
        float bombaZ = round(fisica.z / tileSize) * tileSize;

        fisicaComponent fisicaBomba{bombaX, fisica.y, bombaZ};
        renderComponent renderBomba{1.0f, RED};
        powerUpComponent powerBloque{};

        fisicaBomba.expRange = fisica.expRange; // Copia el rango del jugador
        fisicaBomba.ownerId = jugador.id;
        fisicaBomba.lifetime = 3.0f; // La bomba se auto-destruye en 3 segundos

        em.createEntityComponents(bomba, fisicaBomba, renderBomba, powerBloque);

        fisica.bombsPlaced++;
    }
}

/*
    MoveOrDie
    ---------
    Reduce la vida del jugador si no se mueve, o la aumenta si se mueve.
    INPUTS:
        - em: Referencia al EntityManager.
    OUTPUTS: Ninguno.
*/
void MoveOrDie(EntityManager &em)
{
    em.forEach(EntityType::PLAYER, [&em](const Entity &entidad)
               {
        auto &fisica = em.fisicas.get(entidad.fisica_key);

        if (fisica.x == fisica.prev_x && fisica.z == fisica.prev_z)
        {
            if (fisica.vida > 0.0f)
            {
                fisica.vida -= 1.0f;
            }
        }
        else
        {
            fisica.vida = std::min(fisica.vida + 1.0f, 200.0f);
        }

        fisica.prev_x = fisica.x;
        fisica.prev_z = fisica.z; });
}
