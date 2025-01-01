#include "Enemy.h"
#include <algorithm> // std::clamp
#include <cmath>
#include <iostream>

// Ajusta vx y vz según ax, az y maxSpeed; frena en ejes sin aceleración
MiVector3 Enemy::controlAceleracion(fisicaComponent &fisica)
{
    // Sumar aceleración y clampear
    fisica.vx = std::clamp(fisica.vx + fisica.ax, -fisica.maxSpeed, fisica.maxSpeed);
    fisica.vz = std::clamp(fisica.vz + fisica.az, -fisica.maxSpeed, fisica.maxSpeed);

    // Frenar si no hay aceleración
    if (fisica.ax == 0.0f) fisica.vx = 0.0f;
    if (fisica.az == 0.0f) fisica.vz = 0.0f;

    return { fisica.vx, 0.0f, fisica.vz };
}

MiVector2 Enemy::getPosNpcTile(EntityManager &em)
{
    Entity &npc = em.getEntity(1); 
    auto &fisica = em.fisicas.get(npc.fisica_key);

    // Ajustar si "em.getTilePosition()" ya hace floor, round, etc.
    MiVector2 tilePos = em.getTilePosition({fisica.x, fisica.y, fisica.z});
    return tilePos;
}

// ==============================================
//   Invertir la dirección en los cálculos
// ==============================================
void Enemy::actualizarCamino(std::vector<Conexion*>& camino, EntityManager &em)
{
    if (camino.empty())
    {
        // Nada más que recorrer
        velocidad = {0.0f, 0.0f};
        return;
    }

    // Posición actual del NPC en coordenadas de tiles
    MiVector2 posActualTile = getPosNpcTile(em);

    // Tomamos la primera conexión
    Conexion* c = camino.front();
    
    // Nodo 'to' = adonde queremos ir ahora
    MiVector2 to = {
        static_cast<float>(c->getTo()->getPosX()),
        static_cast<float>(c->getTo()->getPosY())
    };

    // Calculamos la distancia de posActualTile hasta 'to'
    float dx = to.x - posActualTile.x;
    float dy = to.y - posActualTile.y;
    float dist = std::sqrt(dx*dx + dy*dy);

    // Umbral para considerar que “ya llegamos” al nodo 'to'
    const float threshold = 0.1f;

    if (dist < threshold)
    {
        // Hemos llegado a 'to'. Pasamos a la siguiente conexión.
        camino.erase(camino.begin());

        // Si no hay más conexiones, nos detenemos
        if (camino.empty())
        {
            velocidad = {0.0f, 0.0f};
            return;
        }
        // La próxima llamada a actualizarCamino() (en el siguiente frame)
        // usará la siguiente conexión, así que aquí no calculamos más.
    }
    else
    {
        // No hemos llegado a 'to'. Movernos hacia él en dirección cardinal.
        // Decidimos si movemos en X o Y según el valor absoluto
        if (std::fabs(dx) > std::fabs(dy))
        {
            // Movimiento en eje X
            velocidad.x = (dx > 0) ? 1.0f : -1.0f;
            velocidad.y = 0.0f;
        }
        else
        {
            // Movimiento en eje Y
            velocidad.x = 0.0f;

            // Como dijiste que “para arriba” es “-1.0f”
            // invertimos el signo para que (dy > 0) = subir
            velocidad.y = (dy > 0) ? -1.0f : 1.0f;
        }
    }
}


void Enemy::toMove(EntityManager &em, Entity &npc)
{
    auto &fisica = em.fisicas.get(npc.fisica_key);
    fisica.ax = velocidad.x;  // Aceleración en X
    fisica.az = velocidad.y;  // Aceleración en Z
}

void Enemy::update(EntityManager &em)
{
    Entity &npc = em.getEntity(1); // O el NPC que corresponda
    auto &fisica = em.fisicas.get(npc.fisica_key);

    // Ajustamos vx, vz en base a ax, az
    MiVector3 vel3D = controlAceleracion(fisica);

    // Sumamos la velocidad a la posición
    fisica.x += vel3D.x;
    fisica.z += vel3D.z;
}