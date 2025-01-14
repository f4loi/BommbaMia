#include "Enemy.h"
#include <cmath>
#include <iostream>

// Controla las aceleraciones y velocidades
// MiVector3 Enemy::ControlDeAcceleraccion2(fisicaComponent &fisica)
// {
//     // Actualizar velocidades con las aceleraciones
//     fisica.vx = std::clamp(fisica.vx + fisica.ax, -fisica.maxSpeed, fisica.maxSpeed);
//     fisica.vz = std::clamp(fisica.vz + fisica.az, -fisica.maxSpeed, fisica.maxSpeed);

//     // Aplicar desaceleración si no hay entrada en los ejes
//     if (fisica.ax == 0.0f)
//         fisica.vx = 0.0f;
//     if (fisica.az == 0.0f)
//         fisica.vz = 0.0f;

//     return {fisica.vx, 0.0f, fisica.vz};
// }

// Obtiene la posición del NPC en coordenadas de tile
MiVector2 Enemy::posNpcByID(EntityManager &em)
{
    Entity &npc = em.getEntityOfType(EntityType::NPC);

    const auto &fisica = em.fisicas.get(npc.fisica_key);

    MiVector2 tilePos = em.getTilePosition({fisica.z, fisica.y, fisica.x});
    // tilePos.x = static_cast<float>(tilePos.x);
    // tilePos.y = static_cast<float>(tilePos.y);
    return tilePos;
}

// Aplica la velocidad calculada al NPC
void Enemy::toMove(EntityManager &em, Entity &npc)
{
    auto &fisica = em.fisicas.get(npc.fisica_key);

    fisica.vx = velocidad.x;
    fisica.vz = velocidad.y;
}

// Actualiza la posición del NPC basándose en las velocidades
void Enemy::update(EntityManager &em)
{
    // Obtenemos la entidad NPC (ID = 1)
     Entity &npc = em.getEntityOfType(EntityType::NPC);

    // Accedemos al componente de física de la entidad
    auto &fisica = em.fisicas.get(npc.fisica_key);

    // Usamos ControlDeAcceleraccion2 para actualizar velocidades
    // MiVector3 velocity = ControlDeAcceleraccion2(fisica);

    // Actualizamos la posición del NPC
    fisica.x += velocidad.y;
    fisica.z += velocidad.x;
    if(isOnTileEnemy(fisica.x, 2.0f, 0.15f)){
        fisica.tileX = static_cast<int>(fisica.x / 2);
    }
    if(isOnTileEnemy(fisica.z, 2.0f, 0.15f)){
        fisica.tileZ = static_cast<int>(fisica.z / 2);
    }

    // std::cout<<"Estoy en la pos "<<fisica.tileX<<", "<<fisica.tileZ<<"\n";
}

// Actualiza el camino y calcula la velocidad hacia el próximo nodo
void Enemy::actualizarCamino(std::vector<Conexion *> &way, EntityManager &em, Entity &npc)
{
    // MiVector2 posicionNpc = posNpcByID(em);
    // int posNPCTileX = posicionNpc.x;
    // int posNPCTileY = posicionNpc.y;
    auto &fisica = em.fisicas.get(npc.fisica_key);
    int posNPCTileX = fisica.tileZ;
    int posNPCTileY = fisica.tileX;

    if (way.empty())
    {
        velocidad = {0, 0}; // Sin camino, no se mueve
        return;
    }

    // Extraemos los nodos del camino
    MiVector2 nodoActual = {static_cast<float>(way.at(0)->getFrom()->getPosX()),
                            static_cast<float>(way.at(0)->getFrom()->getPosY())};
    MiVector2 nodoSiguiente = {static_cast<float>(way.at(0)->getTo()->getPosX()),
                               static_cast<float>(way.at(0)->getTo()->getPosY())};

    // Si estamos en el nodo actual, avanzamos al siguiente
    if (posNPCTileX == nodoSiguiente.x && posNPCTileY == nodoSiguiente.y)
    {
        std::cout << "Nodos restantes en el camino:\n";
        for (const auto& nodo : way)
        {
            std::cout << "(" << nodo->getFrom()->getPosX() << ", " << nodo->getFrom()->getPosY() << ") -> "
                    << "(" << nodo->getTo()->getPosX() << ", " << nodo->getTo()->getPosY() << ")\n";
        }
        std::cout << "----------------------------\n";

        way.erase(way.begin()); // Eliminamos el nodo visitado
        // if (!way.empty())
        // {
        //     nodoSiguiente = {static_cast<float>(way.at(0)->getFrom()->getPosX()),
        //                      static_cast<float>(way.at(0)->getFrom()->getPosY())};
        // }
    }

    // Calculamos la dirección del movimiento hacia el nodo siguiente
    MiVector2 direccion = {nodoSiguiente.x - posNPCTileX, nodoSiguiente.y - posNPCTileY};

    // Limitamos el movimiento a los ejes cardinales
    if (direccion.x != 0)
    {
        if (direccion.x > 0)
            direccion.x = 0.15;
        else
            direccion.x = -0.15;

        direccion.y = 0; // Forzar movimiento solo en X
    }
    else if (direccion.y != 0)
    {
        if (direccion.y > 0)
            direccion.y = 0.15;
        else
            direccion.y = -0.15;

        direccion.x = 0; // Forzar movimiento solo en Y
    }

    velocidad = direccion;

    // Depuración
    // std::cout << "Posición NPC: (" << fisica.tileZ << ", " << fisica.tileX << ")\n";
    // std::cout << "Nodo Actual: (" << nodoActual.x << ", " << nodoActual.y << ") ->";
    // std::cout << " (" << nodoSiguiente.x << ", " << nodoSiguiente.y << ")\n";
    // std::cout << "Velocidad: (" << velocidad.x << ", " << velocidad.y << ")\n";
    // std::cout << "----------------------------\n";
}

bool Enemy::isOnTileEnemy(float position, float tileSize, float velocity) {
    int tileIndex = static_cast<int>(position / tileSize);
    float exactTilePosition = tileIndex * tileSize;
    return std::abs(position - exactTilePosition) <= velocity; // Permitir un margen pequeño
}

void Enemy::setSpeed(MiVector2 speed){
    velocidad = speed;
}
