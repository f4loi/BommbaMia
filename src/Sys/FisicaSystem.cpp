#include "FisicaSystem.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "MapSystem.h"


//MATRIZ DEL JUEGO
MapSystem matriz;

// Actualiza las físicas de las entidades
void FisicaSystem::update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap)
{
    // Actualizar físicas del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    // Aplicar aceleraciones según el mapa de entradas
    if (inputMap.at("moveRight"))
        fisicaPlayer.x += fisicaPlayer.vx;
    else if (inputMap.at("moveLeft"))
        fisicaPlayer.x -= fisicaPlayer.vx;
    
    if (inputMap.at("moveUp"))
        fisicaPlayer.z -= fisicaPlayer.vz;
    else if (inputMap.at("moveDown"))
        fisicaPlayer.z += fisicaPlayer.vz;

    // Mover al jugador
    // moverEntidad(em, player, fisicaPlayer.ax, fisicaPlayer.az);

    // Actualizar físicas del NPC
    Entity &npc = em.getEntityOfType(EntityType::NPC);
    moverEntidad(em, npc, 0.0f, 0.0f);

    // Resolver colisiones
    irrompibleCollision(em, player);
    destruibleCollision(em, player);
    irrompibleCollision(em, npc);
    destruibleCollision(em, npc);

    // Manejar explosiones y colisiones de bombas
    bombaBloqueRompible(em);

    // Actualizar la caja de colisión del jugador
    fisicaPlayer.updateBoundingBox();
}

// Alinea el movimiento a una cuadrícula
void FisicaSystem::alinearMovimiento(fisicaComponent &fisicas)
{
    const float tileSize = 2.0f; // Tamaño de cada celda en la cuadrícula
    MiVector3 alignedPosition = alinearAlTile({fisicas.x, fisicas.y, fisicas.z}, tileSize);
    bool isAlignedX = fabs(fisicas.x - alignedPosition.x) < 0.01f;
    bool isAlignedZ = fabs(fisicas.z - alignedPosition.z) < 0.01f;

    if (!isAlignedX && !isAlignedZ)
    {
        if (fabs(fisicas.vx) > fabs(fisicas.vz))
        {
            fisicas.vz = 0.0f;
        }
        else
        {
            fisicas.vx = 0.0f;
        }
    }
    if (isAlignedX)
        fisicas.x = alignedPosition.x;
    if (isAlignedZ)
        fisicas.z = alignedPosition.z;
}

// Calcula la posición alineada a la cuadrícula
MiVector3 FisicaSystem::alinearAlTile(const MiVector3 &position, float tileSize)
{
    return MiVector3{
        static_cast<float>(round(position.x / tileSize) * tileSize),
        position.y,
        static_cast<float>(round(position.z / tileSize) * tileSize)};
}

bool FisicaSystem::checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2)
{
    return !(box1.max.x < box2.min.x || box1.min.x > box2.max.x ||
             box1.max.y < box2.min.y || box1.min.y > box2.max.y ||
             box1.max.z < box2.min.z || box1.min.z > box2.max.z);
}

MiVector3 FisicaSystem::checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2)
{
    float distLeft = std::abs(box1.max.x - box2.min.x);
    float distRight = std::abs(box1.min.x - box2.max.x);
    float distFront = std::abs(box1.min.z - box2.max.z);
    float distBack = std::abs(box1.max.z - box2.min.z);

    float minDist = std::min({distLeft, distRight, distFront, distBack});
    if (minDist == distLeft)
        return {-1.0f, 0.0f, 0.0f};
    if (minDist == distRight)
        return {1.0f, 0.0f, 0.0f};
    if (minDist == distFront)
        return {0.0f, 0.0f, 1.0f};
    if (minDist == distBack)
        return {0.0f, 0.0f, -1.0f};
    return {0.0f, 0.0f, 0.0f};
}

void FisicaSystem::irrompibleCollision(EntityManager &em, Entity &e)
{
    auto &player = em.fisicas.get(e.fisica_key);
    BoundingBOX boundingBox = player.boundingBox;
    std::vector<MiVector3> posiciones = getPosicionesCubos();

    for (const auto &pos : posiciones)
    {
        BoundingBOX cubeBox = {
            {pos.x - 1.0f, pos.y - 1.0f, pos.z - 1.0f},
            {pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f}};
        if (checkBoxesCollision(boundingBox, cubeBox))
        {
            MiVector3 dirColision = checkCollisionDirection(boundingBox, cubeBox);
            mapCollision(em, e, dirColision.x, dirColision.z);
            break;
        }
    }

}

void FisicaSystem::destruibleCollision(EntityManager &em, Entity &e)
{
    auto &player = em.fisicas.get(e.fisica_key);
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);

    for (const auto &bloque : bloquesDestruibles)
    {
        auto &physBloque = em.fisicas.get(bloque.fisica_key);
        physBloque.updateBoundingBox();
        if (checkBoxesCollision(player.boundingBox, physBloque.boundingBox))
        {
            MiVector3 dirColision = checkCollisionDirection(player.boundingBox, physBloque.boundingBox);
            mapCollision(em, e, dirColision.x, dirColision.z);
            break;
        }
    }
}

void FisicaSystem::bombaBloqueRompible(EntityManager &em)
{
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    std::vector<Entity> bloquesAEliminar;

    for (Entity &bomba : bombas)
    {
        auto &fisicaBomba = em.fisicas.get(bomba.fisica_key);
        auto &bombBomba = em.bombs.get(bomba.bomb_key);

        if (bombBomba.isExploding && !bombBomba.explosionPropagated)
        {
            bombBomba.explosionPropagated = true;

            std::vector<Entity> bloques = calcularExplosion(em, fisicaBomba, bombBomba);
            bloquesAEliminar.insert(bloquesAEliminar.end(), bloques.begin(), bloques.end());
        }
    }

    for (Entity &bloque : bloquesAEliminar)
    {
        em.eraseEntity(bloque.id);
    }
}

std::vector<MiVector3> FisicaSystem::getPosicionesCubos()
{
    std::vector<MiVector3> posiciones;

    // Parámetros de la cuadrícula
    float tileSize = 2.0f;

    MiVector3 aux{2.0f, 2.0f, 2.0f};
    MiVector3 pos_derecha{26.0f, 0.0f, -4.0f};
    MiVector3 pos_izquierda{-2.0f, 0.0f, -4.0f};
    MiVector3 pos_arriba{0.0f, 0.0f, -2.0f};
    MiVector3 pos_abajo{0.0f, 0.0f, 22.0f};

    std::vector<MiVector3> position = {pos_derecha, pos_arriba, pos_izquierda, pos_abajo};

    int altura_size = 15;
    int anchura_size = 13;
    int queFila = 0;

    for (int i = 0; queFila < 4; i++)
    {
        for (int j = 0; j < altura_size; j++)
        {
            posiciones.push_back(position[queFila]);
            position[queFila].z += aux.z;
        }
        queFila++;
        for (int j = 0; j < anchura_size; j++)
        {
            posiciones.push_back(position[queFila]);
            position[queFila].x += aux.x;
        }
        queFila++;
    }

    // Bloques no destruibles dentro del mapa
    int ancho = 6;
    int alto = 5;
    MiVector3 InicioBloquesNo{2.0f, 0.0f, 2.0f};

    for (int i = 0; i < alto; i++)
    {
        for (int j = 0; j < ancho; j++)
        {
            posiciones.push_back({InicioBloquesNo.x + (4.0f * j), InicioBloquesNo.y, InicioBloquesNo.z});
        }
        InicioBloquesNo.z += 4.0f;
    }

    return posiciones;
}

std::vector<MiVector3> FisicaSystem::getGridCoordinates()
{
    float tileSize = 2.0f;
    int gridWidth = 13;
    int gridHeight = 11;

    float startX = -1.0f;
    float startZ = -1.0f;

    std::vector<MiVector3> gridCoordinates;

    for (int z = 0; z < gridHeight; z++)
    {
        for (int x = 0; x < gridWidth; x++)
        {
            float coordX = startX + (x * tileSize) + (tileSize * 0.5f);
            float coordZ = startZ + (z * tileSize) + (tileSize * 0.5f);
            gridCoordinates.push_back(MiVector3{coordX, 0.0f, coordZ});
        }
    }

    return gridCoordinates;
}

void FisicaSystem::mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ)
{
    auto &fisicas = em.fisicas.get(player.fisica_key);
    std::vector<MiVector3> gridCoordinates = getGridCoordinates();

    MiVector3 closestCell = gridCoordinates[0];
    float minDistance = std::numeric_limits<float>::max();

    for (const auto &cell : gridCoordinates)
    {
        float distance = std::pow(fisicas.x - cell.x, 2) + std::pow(fisicas.z - cell.z, 2);

        if (distance < minDistance)
        {
            minDistance = distance;
            closestCell = cell;
        }
    }

    if (dirColisionX != 0.0f)
    {
        fisicas.x = closestCell.x;
    }
    if (dirColisionZ != 0.0f)
    {
        fisicas.z = closestCell.z;
    }
}

std::vector<Entity> FisicaSystem::calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS)
{
    std::vector<Entity> bloquesAEliminar;
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos();
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    std::vector<Entity> NPCs = em.getEntitiesByType(EntityType::NPC);

    float tileSize = 2.0f;
    int range = bombaPOS.expRange;

    std::vector<std::pair<int, int>> direcciones = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    for (auto [dx, dz] : direcciones)
    {
        for (int step = 1; step <= range; step++)
        {
            int checkX = (int)round(bomba.x / tileSize) + dx * step;
            int checkZ = (int)round(bomba.z / tileSize) + dz * step;

            bool bloqueEncontrado = false;

            for (const MiVector3 &pos : posicionesIrrompibles)
            {
                int irrompibleTileX = (int)(round(pos.x / tileSize));
                int irrompibleTileZ = (int)(round(pos.z / tileSize));

                if (checkX == irrompibleTileX && checkZ == irrompibleTileZ)
                {
                    bloqueEncontrado = true;
                    break;
                }
            }
            if (bloqueEncontrado)
            {
                break;
            }

            for (Entity &destruible : bloquesDestruibles)
            {
                auto &physBloque = em.fisicas.get(destruible.fisica_key);
                int destruibleTileX = (int)(round(physBloque.x / tileSize));
                int destruibleTileZ = (int)(round(physBloque.z / tileSize));

                if (checkX == destruibleTileX && checkZ == destruibleTileZ)
                {
                    bloquesAEliminar.push_back(destruible);
                    bloqueEncontrado = true;
                    break;
                }
            }
            if (bloqueEncontrado)
            {
                break;
            }

            for (Entity &bombaEntidad : bombas)
            {
                auto &physBomba = em.fisicas.get(bombaEntidad.fisica_key);
                auto &bombBomba = em.bombs.get(bombaEntidad.bomb_key);
                int bombaTileX = (int)(round(physBomba.x / tileSize));
                int bombaTileZ = (int)(round(physBomba.z / tileSize));

                if (checkX == bombaTileX && checkZ == bombaTileZ)
                {
                    if (!bombBomba.isExploding)
                    {
                        bombBomba.isExploding = true;
                        bombBomba.lifetime = bombBomba.explosionDuration;
                    }
                    bloqueEncontrado = true;
                    break;
                }
            }
            if (bloqueEncontrado)
            {
                break;
            }

            for (Entity &entidad : em.getEntities())
            {
                if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC)
                {
                    auto &physEntidad = em.fisicas.get(entidad.fisica_key);
                    int entidadTileX = (int)(round(physEntidad.x / tileSize));
                    int entidadTileZ = (int)(round(physEntidad.z / tileSize));

                    if (checkX == entidadTileX && checkZ == entidadTileZ)
                    {
                        physEntidad.vida = 0.0f;
                        bloqueEncontrado = true;
                        break;
                    }
                }
            }
            if (bloqueEncontrado)
            {
                break;
            }
        }
    }

    return bloquesAEliminar;
}


/*================================= EN CONSTRUCCION =============================================*/

// // Maneja el movimiento de una entidad específica
// void FisicaSystem::moverEntidad(EntityManager &em, Entity &e, float ax, float az)
// {
//     auto &fisica = em.fisicas.get(e.fisica_key);

//     // Actualizar velocidades con las aceleraciones
//     fisica.vx = std::clamp(fisica.vx + ax, -fisica.maxSpeed, fisica.maxSpeed);
//     fisica.vz = std::clamp(fisica.vz + az, -fisica.maxSpeed, fisica.maxSpeed);

//     // Aplicar desaceleración si no hay entrada en los ejes
//     if (ax == 0.0f)
//         fisica.vx = 0.0f;
//     if (az == 0.0f)
//         fisica.vz = 0.0f;

//     // Actualizar posición según las velocidades
//     fisica.x += fisica.vx;
//     fisica.z += fisica.vz;

//     // Alinear movimiento si es necesario
//     alinearMovimiento(fisica);

//     // Actualizar la caja de colisión
//     fisica.updateBoundingBox();
// }