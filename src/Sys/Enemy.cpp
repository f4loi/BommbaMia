#include "Enemy.h"
#include <cmath>
#include <iostream>
MiVector3 Enemy::ControlDeAcceleraccion2(fisicaComponent &fisica)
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


MiVector2 Enemy::posNpcByID(EntityManager &em)
{
    // std::vector<Vector2> npcPositions;

    // Entity &npc = em.getEntity(1);

    // const auto &fisica = em.fisicas.get(npc.fisica_key);

    // MiVector2 tilePos = em.getTilePosition({fisica.x, fisica.y, fisica.z});

    // // npcPositions.push_back(tilePos);

    // // return npcPositions;
    // return tilePos;
    return {0,0};
}

void Enemy::toMove(EntityManager &em, Entity &npc)
{
    auto &fisica = em.fisicas.get(npc.fisica_key);

    fisica.ax = velocidad.x;
    fisica.az = velocidad.y;
}

void Enemy::update(EntityManager &em)
{
    // // Obtenemos la entidad NPC (ID = 1)
    // Entity &npc = em.getEntity(1);

    // // Accedemos al componente de física de la entidad
    // auto &fisica = em.fisicas.get(npc.fisica_key);

    // // Usamos ControlDeAcceleraccion para actualizar las velocidades y obtener el nuevo vector
    // MiVector3 velocity = ControlDeAcceleraccion2(fisica);

    // // Actualizamos la posición del NPC basándonos en las nuevas velocidades
    // fisica.x += velocity.x;
    // fisica.z += velocity.z;   
}



void Enemy::actualizarCamino(std::vector<Conexion*>& way, EntityManager &em){
    MiVector2 posicionNpc = posNpcByID(em);
    // Vector2 posicionTileNpc = {static_cast<float>(posicionNpc.x), static_cast<float>(posicionNpc.y)};

    // posicionNpc.x = posicionNpc.x + 4;
    // posicionNpc.y = posicionNpc.y + 7;
    if(way.size() == 0){
        return;
    }
    
    MiVector2 nodoLast = {static_cast<float>(way.at(0)->getFrom()->getPosX()), static_cast<float>(way.at(0)->getFrom()->getPosY())};
    MiVector2 nodoNext = {static_cast<float>(way.at(0)->getTo()->getPosX()), static_cast<float>(way.at(0)->getTo()->getPosY())};
    MiVector2 speed = {0,0};

    std::cout << " |[" << way.size() << "]| ";
    if(nodoLast.x == posicionNpc.x && nodoLast.y == posicionNpc.y){
        way.erase(way.begin());
        speed = {nodoNext.x - posicionNpc.x, nodoNext.y - posicionNpc.y};
        std::cout <<"BORRANDO NODO"<< std::endl;
        
        if(lastVelocidad.x != 0 && lastVelocidad.y != 0){
            lastVelocidad = speed;
        }else{
            lastVelocidad = velocidad;
        }
    }
    else{
        speed = {nodoLast.x - posicionNpc.x, nodoLast.y - posicionNpc.y};
        std::cout <<"MOVIENDO A NODO LAST"<< std::endl;
    }

    if(((speed.x + lastVelocidad.x) != 0) && ((speed.y + lastVelocidad.y) != 0)){
        velocidad.x = speed.x + lastVelocidad.x;
        velocidad.y = speed.y + lastVelocidad.y;
    }
    else {
        velocidad = speed;
    }


    // std::cout << "Nodo Last: (" << nodoLast.x << ", " << nodoLast.y << ") ->";
    // std::cout << " (" << nodoNext.x << ", " << nodoNext.y << ")";
    // std::cout << " |[" << way.size() << "]|" << std::endl;
    // std::cout << "Velocidad: " << velocidad.x << ", " << velocidad.y << std::endl;
    // std::cout << "Posicion NPC: " << posicionNpc.x << ", " << posicionNpc.y << std::endl;
    // std::cout << "=================================" << std::endl;
}