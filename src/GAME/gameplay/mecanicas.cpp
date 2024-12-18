#include "mecanicas.h"
#include <cmath> // Para funciones matemáticas
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include "../ECS/entity.h"
#include "../ECS/EntityManager.h"
#include <chrono>

bool npcMovementEnabled = true; // Movimiento activado por defecto

/*===============METODOS PARA GAMEPLAY===================*/
void manejarInputsJugador(EntityManager &em, int &seleccionActual, Entity &jugador)
{
    auto entities = em.getEntities();
    for (auto &entity : entities)
    {
        if (entity.type == EntityType::PLAYER)
        {
            InputsKeyboared(em, entity);
            gestionarMenuPowerUps(seleccionActual, entity, em);
            break;
        }
    }
}

void alternarMovimientoNPC(bool &npcMovementEnabled)
{
    if (IsKeyPressed(KEY_P))
    {
        npcMovementEnabled = !npcMovementEnabled;
    }
}

void moverNPCs(EntityManager &em, bool npcMovementEnabled, Entity &jugador)
{
    if (npcMovementEnabled)
    {
        auto entities = em.getEntities();
        for (auto &entity : entities)
        {
            if (entity.type == EntityType::NPC)
            {
                Vector3 direccion = calcularMovimientoNPC(entity, jugador, em);
                moverNPC(entity, direccion, em);
            }
        }
    }
}

void actualizarBombas(EntityManager &em, AudioSystem &audioSystem, float deltaTime, std::vector<int> &entitiesToRemove)
{
    auto entities = em.getEntities();
    for (auto &e : entities)
    {
        if (e.type == EntityType::BOMBA)
        {
            auto &fisica = em.fisicas.get(e.fisica_key);
            auto &sound = em.sounds.get(e.sound_key);
            auto pos = em.getTilePosition({fisica.x, fisica.y, fisica.z});
            std::cout << "posicion de la bomba: " << pos.x << " " << pos.y << std::endl;

            if (!fisica.isExploding)
            {
                fisica.lifetime -= deltaTime;
                if (fisica.lifetime <= 0.0f)
                {
                    fisica.isExploding = true;
                    audioSystem.playEvent(sound.eventPath);
                    fisica.lifetime = fisica.explosionDuration;
                }
            }
            else
            {
                propagarExplosiones(em, e);
                fisica.lifetime -= deltaTime;
                if (fisica.lifetime <= 0.0f)
                {
                    entitiesToRemove.push_back(e.id);
                }
            }
        }
    }
}

void eliminarEntidades(EntityManager &em, const std::vector<int> &entitiesToRemove)
{
    for (int id : entitiesToRemove)
    {
        em.eraseEntity(id);
    }
}

void propagarExplosiones(EntityManager &em, const Entity &e)
{
    // Obtén el componente físico de la bomba que está explotando
    auto &fisica = em.fisicas.get(e.fisica_key);

    // Recorre todas las entidades
    auto entities = em.getEntities();
    for (auto &other : entities)
    {
        // Verifica si es otra bomba y no es la misma que está explotando
        if (other.type == EntityType::BOMBA && other.id != e.id)
        {
            auto &otherFisica = em.fisicas.get(other.fisica_key); // Obtén la física de la otra bomba
            if (!otherFisica.isExploding && tocaBomba(fisica, otherFisica))
            {
                // Marca la otra bomba como explotando
                otherFisica.isExploding = true;
                otherFisica.lifetime = otherFisica.explosionDuration;
            }
        }
    }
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
void gameplay(EntityManager &em, int &seleccionActual, Entity &jugador, AudioSystem &audioSystem)
{
    float deltaTime = GetFrameTime();
    static bool npcMovementEnabled = true; // Inicializar si es necesario
    std::vector<int> entitiesToRemove;

    manejarInputsJugador(em, seleccionActual, jugador);
    alternarMovimientoNPC(npcMovementEnabled);
    moverNPCs(em, npcMovementEnabled, jugador);
    actualizarBombas(em, audioSystem, deltaTime, entitiesToRemove);
    eliminarEntidades(em, entitiesToRemove);
    MoveOrDie(em);
}

/*======================================================================================================*/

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
        soundComponent soundBomba{
            "event:/Gameplay/Explosion", // Ruta del evento
            false,                       // No reproducir inmediatamente
            false,                       // No en bucle
            false,                       // No está reproduciendo todavía
            1.0f                         // Volumen predeterminado
        };

        fisicaBomba.expRange = fisica.expRange; // Copia el rango del jugador
        fisicaBomba.ownerId = jugador.id;
        fisicaBomba.lifetime = 3.0f; // La bomba se auto-destruye en 3 segundos

        em.createEntityComponents(bomba, fisicaBomba, renderBomba, powerBloque, soundBomba);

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

/*
    tocaBomba
    ---------
    Verifica si una bomba en explosión está dentro del rango de otra bomba.
    INPUTS:
        - explodingBomb: Componente físico de la bomba que está explotando.
        - otherBomb: Componente físico de otra bomba a verificar.
    OUTPUTS:
        - bool: True si las bombas están dentro del rango de explosión, False en caso contrario.
*/
bool tocaBomba(const fisicaComponent &explodingBomb, const fisicaComponent &otherBomb)
{
    float dx = std::abs(explodingBomb.x - otherBomb.x); // Distancia en el eje X
    float dz = std::abs(explodingBomb.z - otherBomb.z); // Distancia en el eje Z

    // Verificar si están alineadas en un eje y dentro del rango de explosión
    return ((dx == 0 && dz <= explodingBomb.expRange * 2.0f) ||
            (dz == 0 && dx <= explodingBomb.expRange * 2.0f));
}

/*
    aplicarPowerUp
    ---------------
    Aplica un power-up específico al jugador, modificando sus atributos.
    INPUTS:
        - jugador: Referencia a la entidad del jugador.
        - tipo: Tipo de power-up a aplicar.
        - em: Referencia al EntityManager.
    OUTPUTS: Ninguno.
*/
void aplicarPowerUp(Entity &jugador, PowerUpType tipo, EntityManager &em)
{
    auto &fisica = em.fisicas.get(jugador.fisica_key);

    switch (tipo)
    {
    case PowerUpType::BOMB_UP:
        fisica.maxBombs += 1; // Incrementar bombas máximas
        break;

    case PowerUpType::BOMB_DOWN:
        if (fisica.maxBombs > 0)
            fisica.maxBombs -= 1; // Reducir bombas máximas con mínimo de 0
        break;

    case PowerUpType::EXP_RANGE_UP:
        if (fisica.expRange < 9)
            fisica.expRange += 1; // Incrementar rango de explosión con máximo de 9
        break;

    case PowerUpType::EXP_RANGE_DOWN:
        if (fisica.expRange > 0)
            fisica.expRange -= 1; // Reducir rango de explosión con mínimo de 0
        break;

    case PowerUpType::EXP_RANGE_MAX:
        fisica.expRange = 9; // Establecer rango de explosión al máximo
        break;

    case PowerUpType::SPEED_UP:
        fisica.maxSpeed += 0.1f; // Incrementar velocidad máxima
        break;

    case PowerUpType::SPEED_DOWN:
        if (fisica.maxSpeed > 1.0f)
            fisica.maxSpeed -= 0.1f; // Reducir velocidad máxima con mínimo de 1.0
        break;

    default:
        break;
    }
}

/*
    gestionarMenuPowerUps
    ----------------------
    Gestiona la navegación y selección del menú de power-ups.
    INPUTS:
        - seleccionActual: Índice del elemento actualmente seleccionado en el menú.
        - jugador: Referencia a la entidad del jugador.
        - em: Referencia al EntityManager.
    OUTPUTS: Ninguno.
*/
void gestionarMenuPowerUps(int &seleccionActual, Entity &jugador, EntityManager &em)
{
    // Lista de power-ups disponibles
    std::vector<PowerUpType> powerUps = {
        PowerUpType::BOMB_UP,
        PowerUpType::BOMB_DOWN,
        PowerUpType::EXP_RANGE_UP,
        PowerUpType::EXP_RANGE_DOWN,
        PowerUpType::EXP_RANGE_MAX,
        PowerUpType::SPEED_UP,
        PowerUpType::SPEED_DOWN};

    // Navegar por el menú
    if (IsKeyPressed(KEY_M)) // Avanzar en el menú
    {
        seleccionActual = (seleccionActual + 1) % powerUps.size();
    }
    if (IsKeyPressed(KEY_N)) // Retroceder en el menú
    {
        seleccionActual = (seleccionActual - 1 + powerUps.size()) % powerUps.size();
    }

    // Aplicar el power-up seleccionado
    if (IsKeyPressed(KEY_ENTER))
    {
        aplicarPowerUp(jugador, powerUps[seleccionActual], em);
    }
}

Vector3 calcularMovimientoNPC(const Entity &npc, const Entity &objetivo, EntityManager &em)
{
    // Obtiene el componente físico del NPC y del objetivo
    auto &fisicaNPC = em.fisicas.get(npc.fisica_key);
    auto &fisicaObjetivo = em.fisicas.get(objetivo.fisica_key);

    // Calcula las diferencias en posición
    float dx = fisicaObjetivo.x - fisicaNPC.x;
    float dz = fisicaObjetivo.z - fisicaNPC.z;

    // Normaliza la dirección para mantener una velocidad constante
    float magnitud = std::sqrt(dx * dx + dz * dz);
    if (magnitud > 0.0f)
    {
        dx /= magnitud;
        dz /= magnitud;
    }

    // Aplica la aceleración máxima del NPC
    float ax = dx * fisicaNPC.maxSpeed;
    float az = dz * fisicaNPC.maxSpeed;

    return {ax, 0.0f, az};
}

void moverNPC(Entity &npc, Vector3 direccion, EntityManager &em)
{
    auto &fisica = em.fisicas.get(npc.fisica_key);

    // Actualiza la aceleración y la velocidad del NPC
    fisica.ax = direccion.x;
    fisica.az = direccion.z;

    fisica.vx = std::clamp(fisica.vx + fisica.ax, -fisica.maxSpeed, fisica.maxSpeed);
    fisica.vz = std::clamp(fisica.vz + fisica.az, -fisica.maxSpeed, fisica.maxSpeed);

    // Aplica el movimiento al NPC
    fisica.x += fisica.vx;
    fisica.z += fisica.vz;
}
