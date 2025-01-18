#include "FisicaSystem.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "MapSystem.h"
#include "GameplaySystem.h"
#include "../utils/Const.h"

// Actualiza las físicas de las entidades
void FisicaSystem::update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, GameplaySystem &gameplaySystem)
{
    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    // Actualizar físicas del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    // mover al player
    moverEntityPorTeclado(inputMap, player, em);

    // Actualizar físicas del NPC
    Entity &npc = em.getEntityOfType(EntityType::NPC);
    const auto &fisica = em.fisicas.get(npc.fisica_key);
    // Comprobar colisiones del player con los bloques
    entidadBloqueCollision(em, player, mapMatrix);
    // entidadBloqueCollision(em, npc, mapMatrix);
    auto &fisica2 = em.fisicas.get(npc.fisica_key);
    // Manejar explosiones y colisiones de bombas
    bombaBloqueRompible(em, mapMatrix, mapSystem);

    collisionPersonajePowerUp(em, player, gameplaySystem);
    collisionPersonajePowerUp(em, npc, gameplaySystem);

    // Actualizar la caja de colisión del jugador
    fisicaPlayer.updateBoundingBox();
    collisionPersonajeBomba(em, player, mapSystem);

    handleExplosionRastroCollisions(em, mapSystem);
}

/*
    Maneja las colisiones entre entidades y los rastros de explosión, eliminando las entidades afectadas
    INPUT: EntityManager
    OUTPUT: Nada
*/
void FisicaSystem::handleExplosionRastroCollisions(EntityManager &em, MapSystem &mapSystem)
{
    updateExplosionRastros(0.016f, mapSystem);
    for (const auto &rastro : explosionRastros)
    {
        mapSystem.setTile(rastro.tileX, rastro.tileZ, BOMBA);
        for (Entity &entidad : em.getEntities())
        {
            if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC)
            {
                auto &physEntidad = em.fisicas.get(entidad.fisica_key);
                int entidadTileX = static_cast<int>(round(physEntidad.x / 2.0f));
                int entidadTileZ = static_cast<int>(round(physEntidad.z / 2.0f));

                if (rastro.tileX == entidadTileX && rastro.tileZ == entidadTileZ)
                {
                    explosionRastros.clear(); // Borro todos los rastros de bombas que haya
                    physEntidad.vida = -2.0f; // Mata al personaje
                }
            }
        }
    }
}

/*
    Mueve al Player por teclado (Arriba, abajo, izquierda, derecha)
    INPUT: &InputMap, Entity (el que se quiera manejar por teclado), EntityManager
    OUTPUT: nada
*/
void FisicaSystem::moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, Entity &player, EntityManager &em)
{

    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    if (inputMap.at("moveRight"))
    {
        fisicaPlayer.x += fisicaPlayer.vx;
    }
    else if (inputMap.at("moveLeft"))
        fisicaPlayer.x -= fisicaPlayer.vx;

    if (inputMap.at("moveUp"))
        fisicaPlayer.z -= fisicaPlayer.vz;
    else if (inputMap.at("moveDown"))
        fisicaPlayer.z += fisicaPlayer.vz;
}

/*
    Alinea la posición de una entidad en la cuadrícula
    INPUT: fisicaComponent (de la entidad que se quiera alinear)
    OUTPUT: nada
*/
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

/*
    Alinea una posición a las coordenadas de un tile
    INPUT: const MiVector3, float
    OUTPUT: MiVector3 (coordenadas alineadas al tile)
*/
MiVector3 FisicaSystem::alinearAlTile(const MiVector3 &position, float tileSize)
{
    return MiVector3{
        static_cast<float>(round(position.x / tileSize) * tileSize),
        position.y,
        static_cast<float>(round(position.z / tileSize) * tileSize)};
}

/*
    Verifica si dos cajas delimitadoras están colisionando
    INPUT: BoundingBOX, BoundingBOX
    OUTPUT: bool (true si colisionan, false si no)
*/
bool FisicaSystem::checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2)
{
    return !(box1.max.x < box2.min.x || box1.min.x > box2.max.x ||
             box1.max.y < box2.min.y || box1.min.y > box2.max.y ||
             box1.max.z < box2.min.z || box1.min.z > box2.max.z);
}

/*
    Verifica la dirección de colisión entre dos BoundingBOX
    INPUT: BoundingBOX, BoundingBOX
    OUTPUT: MiVector3 (dirección de la colisión)
*/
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

/*
    Obtiene las posiciones de los cubos irrompibles según la matriz (en la matriz estos bloques son el '1')
    INPUT: std::vector<std::vector<int>> mapMatrix (matriz que representa el mapa)
    OUTPUT: std::vector<MiVector3> (vector con las posiciones de los cubos)
*/
std::vector<MiVector3> FisicaSystem::getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix)
{
    std::vector<MiVector3> posiciones;

    // Parámetros de la cuadrícula
    float tileSize = 2.0f;

    // Recorrer la matriz para obtener posiciones de cubos (valor 1)
    for (int i = 0; i < mapMatrix.size(); i++) // Filas
    {
        for (int j = 0; j < mapMatrix[i].size(); j++) // Columnas
        {
            if (mapMatrix[i][j] == 1) // Solo cubos no destructibles
            {
                MiVector3 cubePos = {j * tileSize, 0.0f, i * tileSize};
                posiciones.push_back(cubePos);
            }
        }
    }

    return posiciones;
}

/*
    Llama a los metodo que manejan las colisiones entre entidades y bloques en un mapa de juego.
    INPUT: EntityManage, Entity, std::vector<std::vector<int>> &mapMatrix (matriz del mapa)
    OUTPUT: nada
*/
void FisicaSystem::entidadBloqueCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix)
{
    auto &npc = em.getEntityOfType(EntityType::NPC);
    auto &fisica = em.fisicas.get(npc.fisica_key);
    irrompibleCollision(em, e, mapMatrix);
    destruibleCollision(em, e);
}

/*
    Maneja las colisiones entre el jugador y los bloques irrompibles.
    INPUT: EntityManager, Entity, std::vector<std::vector<int>> &mapMatrix (matriz del mapa)
    OUTPUT: nada
*/
void FisicaSystem::irrompibleCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix)
{
    auto &player = em.fisicas.get(e.fisica_key);
    BoundingBOX boundingBox = player.boundingBox;
    std::vector<MiVector3> posiciones = getPosicionesCubos(mapMatrix);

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

/*
    Maneja las colisiones entre el jugador y bloques destruibles.
    INPUT: EntityManage, Entity
    OUTPUT: nada
*/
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

/*
    -----ESTE TENGO QUE APAÑARLO MEJOR------
    Maneja la explosión de una bomba y su efecto en bloques destructibles.
    INPUT: EntityManager, const std::vector<std::vector<int>> &mapMatrix (matriz del mapa), MapSystem (sistema para manejar el mapa)
    OUTPUT: nada
*/
void FisicaSystem::bombaBloqueRompible(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem)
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

            // Obtener bloques afectados por la explosión
            std::vector<Entity> bloques = calcularExplosion(em, fisicaBomba, bombBomba, mapMatrix);
            bloquesAEliminar.insert(bloquesAEliminar.end(), bloques.begin(), bloques.end());
        }
    }

    // Procesar bloques eliminados
    for (Entity &bloque : bloquesAEliminar)
    {
        auto &fisicaBloque = em.fisicas.get(bloque.fisica_key);

        // Convertir coordenadas del bloque en índices de la matriz
        int tileX = static_cast<int>(fisicaBloque.x / 2.0f);
        int tileZ = static_cast<int>(fisicaBloque.z / 2.0f);

        // Verificar si hay un power-up asociado en la matriz
        if (tileZ >= 0 && tileZ < mapMatrix.size() &&
            tileX >= 0 && tileX < mapMatrix[0].size())
        {
            int tileValue = mapMatrix[tileZ][tileX];

            if (tileValue >= 100)
            { // Si hay un power-up (asumiendo valores >= 100)
                int powerUpType = tileValue - 100;

                // Crear entidad POWERUP
                Entity &powerUp = em.createEntity(EntityType::POWERUP);
                fisicaComponent fisicaPowerUp{fisicaBloque.x, fisicaBloque.y, fisicaBloque.z};
                powerUpComponent powerUpComp{static_cast<PowerUpType>(powerUpType)};
                renderComponent renderPowerUp{1.0f, MiColor{60, 30, 255, 255}};
                soundComponent soundPowerUp{};
                bombaComponent bombaPowerUp{};
                iaComponent pwuptieneBT{false};
                em.createEntityComponents(powerUp, fisicaPowerUp, renderPowerUp, powerUpComp, soundPowerUp, bombaPowerUp, pwuptieneBT);
            }
            if (tileValue >= 100)
            {
                int powerUpType = tileValue - 100;
                mapSystem.setTile(tileX, tileZ, powerUpType);
            }
            else
            {
                mapSystem.setTile(tileX, tileZ, 0);
            }
        }

        // Eliminar el bloque de la entidad manager
        em.eraseEntity(bloque.id);
        iaSystem.agregarNodo(tileZ, tileX);
    }
}

/*
    Genera las coordenadas de la cuadrícula de tiles.
    INPUT: nada
    OUTPUT: std::vector<MiVector3> (coordenadas de la cuadrícula)
*/
std::vector<MiVector3> FisicaSystem::getGridCoordinates()
{
    float tileSize = 2.0f;
    int gridWidth = 13;
    int gridHeight = 11;

    float startX = 1.0f;
    float startZ = 1.0f;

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

/*
    Resuelve la colisión del PLAYER con el mapa, alineando su posición a la celda más cercana en la cuadrícula.
    INPUT: EntityManager, Entity, float dirColisionX, float dirColisionZ
    OUTPUT: nada
*/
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

/*****************************************************************************************/
/*                            Colisiones con la explosión                                */
/*****************************************************************************************/

/*
    Calcula la explosión de las bombas y encuentra los bloques afectados para parar la propagacioón (rompibles e irrompibles).
    INPUT: EntityManager, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix
    OUTPUT: std::vector<Entity> (bloques afectados por la explosión)
*/
std::vector<Entity> FisicaSystem::calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix)
{
    std::vector<Entity> bloquesAEliminar;
    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos(mapMatrix);
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    float tileSize = 2.0f;
    int range = bombaPOS.expRange;

    std::vector<std::pair<int, int>> direcciones = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    for (auto [dx, dz] : direcciones)
    {
        for (int step = 1; step <= range; step++)
        {
            int checkX = (int)round(bomba.x / tileSize) + dx * step;
            int checkZ = (int)round(bomba.z / tileSize) + dz * step;

            // si la explosión encuentra un bloque (rompible o irrompible), sale del for interno y calcula en la siguiente dirección (el for externo)
            if (calcularExplosionConIrrompible(checkX, checkZ, posicionesIrrompibles, tileSize))
                break;
            if (calcularExplosionConDestruible(checkX, checkZ, bloquesDestruibles, bloquesAEliminar, em, tileSize, bombaPOS))
                break;

            // si la explosión no encuentra ningún bloque, ese tile se añade a mi explosionRastros
            explosionRastros.push_back({bombaPOS.explosionDuration, checkX, checkZ});
        }
    }
    return bloquesAEliminar;
}

/*
    Verifica si la explosión de la bomba choca con un bloque irrompible.
    INPUT: int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize
    OUTPUT: bool (true si hay colisión con un bloque irrompible, false en caso contrario)
*/
bool FisicaSystem::calcularExplosionConIrrompible(int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize)
{
    for (const MiVector3 &pos : posicionesIrrompibles)
    {
        int irrompibleTileX = (int)(round(pos.x / tileSize));
        int irrompibleTileZ = (int)(round(pos.z / tileSize));
        if (checkX == irrompibleTileX && checkZ == irrompibleTileZ)
        {
            return true;
        }
    }
    return false;
}

/*
     Verifica si la explosión de la bomba choca con un bloque destuible.
    INPUT: int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager, float tileSize
    OUTPUT: bool (true si hay colisión con un bloque destruible, false en caso contrario)
*/
bool FisicaSystem::calcularExplosionConDestruible(int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager &em, float tileSize, bombaComponent &bombaPOS)
{
    for (Entity &destruible : bloquesDestruibles)
    {
        auto &physBloque = em.fisicas.get(destruible.fisica_key);
        int destruibleTileX = (int)(round(physBloque.x / tileSize));
        int destruibleTileZ = (int)(round(physBloque.z / tileSize));
        if (checkX == destruibleTileX && checkZ == destruibleTileZ)
        {
            explosionRastros.push_back({bombaPOS.explosionDuration, checkX, checkZ});
            bloquesAEliminar.push_back(destruible);
            return true;
        }
    }
    return false;
}

/*
    Calcula si la explosión de una bomba choca con otra bomba
    INPUT: int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize
    OUTPUT: bool (true si hay una bomba en explosión en esa posición, false en caso contrario)
*/
bool FisicaSystem::calcularExplosionConBomba(int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize)
{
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
            return true;
        }
    }
    return false;
}

/*
    Verifica si la explosin de la bomba choca con el PLAYER o con el NPC o está dentro de un rastro de explosión.
    INPUT: int checkX, int checkZ, EntityManager, float tileSize
    OUTPUT: bool (true si hay un personaje o rastro de explosión en esa posición, false en caso contrario)
*/
bool FisicaSystem::calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize)
{
    for (Entity &entidad : em.getEntities())
    {
        if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC)
        {
            auto &physEntidad = em.fisicas.get(entidad.fisica_key);
            int entidadTileX = (int)(round(physEntidad.x / tileSize));
            int entidadTileZ = (int)(round(physEntidad.z / tileSize));

            if (checkX == entidadTileX && checkZ == entidadTileZ)
            {
                explosionRastros.clear(); // Borro todos los rastros de bombas que haya
                physEntidad.vida = -2.0f; // Mata al personaje
                return true;
            }
        }
    }

    // Comprobar si la posición está dentro de un rastro de explosión
    for (const auto &rastro : explosionRastros)
    {
        if (rastro.tileX == checkX && rastro.tileZ == checkZ)
        {
            return true; // Devuelve true para detener la propagación si es necesario
        }
    }

    return false;
}

/*
    Actualiza la duración de los rastros de explosión, eliminando aquellos cuya duración ha acabado.
    INPUT: float deltaTime
    OUTPUT: Nada
*/
void FisicaSystem::updateExplosionRastros(float deltaTime, MapSystem &mapSystem)
{
    for (const auto &rastro : explosionRastros)
    {
        mapSystem.setTile(rastro.tileX, rastro.tileZ, 0);
    }
    explosionRastros.erase(

        std::remove_if(explosionRastros.begin(), explosionRastros.end(), [deltaTime](ExplosionRastro &rastro)
                       {
                           rastro.remainingTime -= deltaTime;
                           return rastro.remainingTime <= 0; }),
        explosionRastros.end());
}

/****************************************************************************************************/
/****************************************************************************************************/

/*
    Verifica si una entidad (el PLAYER) colisiona con algún power-up y se le aplica ese power-up.
    INPUT: EntityManager, Entity, GameplaySystem
    OUTPUT: Nada
*/
void FisicaSystem::collisionPersonajePowerUp(EntityManager &em, Entity &e, GameplaySystem &gameplay)
{
    auto &jugador = em.fisicas.get(e.fisica_key);
    auto &jugadorPW = em.powerUps.get(e.powerUp_key);

    for (Entity &entidad : em.getEntities())
    {

        if (entidad.type == EntityType::POWERUP)
        {
            auto &powerupFisicas = em.fisicas.get(entidad.fisica_key);
            auto &powerup = em.powerUps.get(entidad.powerUp_key);
            powerupFisicas.updateBoundingBox();

            if (checkBoxesCollision(jugador.boundingBox, powerupFisicas.boundingBox))
            {
                // Se le añade el powerUp al jugador, se le aplica y se borra
                jugadorPW.collectedPowerUps.push_back(powerup.type);
                gameplay.aplicarPowerUp(e, powerup.type);
                em.eraseEntity(entidad.id);
            }
        }
    }
}

/*
    Maneja la colisión del personaje con bombas, si tiene el power-up de PushBombs, llamará al metodo empujarBomba
    INPUT: EntityManager, Entity, MapSystem
    OUTPUT: Nada
*/
void FisicaSystem::collisionPersonajeBomba(EntityManager &em, Entity &e, MapSystem &mapSystem)
{
    auto &jugadorFisicas = em.fisicas.get(e.fisica_key);

    for (Entity &entidad : em.getEntities())
    {
        if (entidad.type == EntityType::BOMBA)
        {
            auto &bombaFisica = em.fisicas.get(entidad.fisica_key);

            bombaFisica.updateBoundingBox();

            // Comprobar si el jugador colisiona con la bomba
            bool colisiona = checkBoxesCollision(bombaFisica.boundingBox, jugadorFisicas.boundingBox);

            if (!bombaFisica.encimaBomba)
            {
                // Activar la bomba solo si el jugador ya no está colisionando
                if (!colisiona)
                {
                    bombaFisica.encimaBomba = true;
                }
                continue; // Ignorar colisiones mientras no esté activa
            }

            // Si el personaje colisona con la boma y tiene el powerUp de empujar bombas
            if (colisiona && jugadorFisicas.canPushBombs)
            {
                // Detectar la dirección de la colisión
                MiVector3 direccionEnLaQueChoca = checkCollisionDirection(bombaFisica.boundingBox, jugadorFisicas.boundingBox);
                empujarBomba(em, entidad, direccionEnLaQueChoca, mapSystem);
            }
        }
    }
}

/*
    Empuja una bomba en una dirección hasta que se detecta una colisión o se alcanza un límite de pasos.
    INPUT: EntityManager, la bomba que es empujada, la dirección en la que le chocan a la bomba
    OUTPUT: Nada
*/
void FisicaSystem::empujarBomba(EntityManager &em, Entity &bomba, MiVector3 &direccionEnLaQueChoca, MapSystem &mapSystem)
{
    auto &bombaFisica = em.fisicas.get(bomba.fisica_key);

    // Obtener todos los elementos que podrían colisionar
    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos(mapSystem.getMap());
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    std::vector<Entity> otrasBombas = em.getEntitiesByType(EntityType::BOMBA);

    float tileSize = 2.0f;
    int maxSteps = 100; // Límite de pasos para evitar bucles infinitos
    int stepCount = 0;

    while (stepCount < maxSteps)
    {
        stepCount++;

        // Calcular la nueva posición tentativa de la bomba
        int nuevoTileX = (int)(round(bombaFisica.x / tileSize)) + (int)direccionEnLaQueChoca.x;
        int nuevoTileZ = (int)(round(bombaFisica.z / tileSize)) + (int)direccionEnLaQueChoca.z;

        // Verificar colisión con bloques irrompibles
        bool colisiona = false;
        for (const auto &pos : posicionesIrrompibles)
        {
            int irrompibleTileX = (int)(round(pos.x / tileSize));
            int irrompibleTileZ = (int)(round(pos.z / tileSize));
            if (nuevoTileX == irrompibleTileX && nuevoTileZ == irrompibleTileZ)
            {
                colisiona = true;
                break;
            }
        }

        // Verificar colisión con bloques destruibles
        for (const auto &bloque : bloquesDestruibles)
        {
            auto &bloqueFisica = em.fisicas.get(bloque.fisica_key);
            int bloqueTileX = (int)(round(bloqueFisica.x / tileSize));
            int bloqueTileZ = (int)(round(bloqueFisica.z / tileSize));
            if (nuevoTileX == bloqueTileX && nuevoTileZ == bloqueTileZ)
            {
                colisiona = true;
                break;
            }
        }

        // Verificar colisión con otras bombas
        for (const auto &otraBomba : otrasBombas)
        {
            if (otraBomba.id == bomba.id)
                continue; // Ignorar la misma bomba
            auto &otraBombaFisica = em.fisicas.get(otraBomba.fisica_key);
            int otraBombaTileX = (int)(round(otraBombaFisica.x / tileSize));
            int otraBombaTileZ = (int)(round(otraBombaFisica.z / tileSize));
            if (nuevoTileX == otraBombaTileX && nuevoTileZ == otraBombaTileZ)
            {
                colisiona = true;
                break;
            }
        }

        // Detener el movimiento si hay colisión
        if (colisiona)
        {
            break;
        }

        // Mover la bomba a la nueva posición
        bombaFisica.x = nuevoTileX * tileSize;
        bombaFisica.z = nuevoTileZ * tileSize;

        bombaFisica.tileX = (int)(round(bombaFisica.x / 2));
        bombaFisica.tileZ = (int)(round(bombaFisica.z / 2));
    }

    // Alinear la bomba a la cuadrícula tras el último movimiento
    alinearMovimiento(bombaFisica);
}

void FisicaSystem::saveIaSystem(IASystem &iaSystem)
{
    this->iaSystem = iaSystem;
}

/*
    Devuelve el vector de rastro de las bombas.
    INPUT: Nada
    OUTPUT: el vector de explosionrastro
*/
const std::vector<ExplosionRastro>& FisicaSystem::getExplosionRastros() const {
        return explosionRastros;
    }