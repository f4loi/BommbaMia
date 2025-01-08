#include "FisicaSystem.h"
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "MapSystem.h"
#include "GameplaySystem.h"



// Actualiza las físicas de las entidades
void FisicaSystem::update(EntityManager &em, const std::unordered_map<std::string, bool> &inputMap, MapSystem &mapSystem, GameplaySystem &gameplaySystem){
    const auto &mapMatrix = mapSystem.getMap(); // Obtiene el mapa
    // Actualizar físicas del jugador
    Entity &player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    //mover al player
    moverEntityPorTeclado(inputMap, player, em);

    // Actualizar físicas del NPC
    Entity &npc = em.getEntityOfType(EntityType::NPC);
    const auto &fisica = em.fisicas.get(npc.fisica_key);
    // Comprobar colisiones del player con los bloques
    entidadBloqueCollision(em, player, mapMatrix);
    entidadBloqueCollision(em, npc, mapMatrix);
    auto &fisica2 = em.fisicas.get(npc.fisica_key);
    // Manejar explosiones y colisiones de bombas
    bombaBloqueRompible(em, mapMatrix, mapSystem);

    collisionPersonajePowerUp(em, player, gameplaySystem);
    collisionPersonajePowerUp(em, npc, gameplaySystem);


    // Actualizar la caja de colisión del jugador
    fisicaPlayer.updateBoundingBox();
    collisionPersonajeBomba(em, player, mapSystem);

    updateExplosionTrails(0.016f);
    for (const auto &trail : explosionTrails) {
    for (Entity &entidad : em.getEntities()) {
        if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC) {
            auto &physEntidad = em.fisicas.get(entidad.fisica_key);
            int entidadTileX = (int)(round(physEntidad.x / 2.0f));
            int entidadTileZ = (int)(round(physEntidad.z / 2.0f));
            
            if (trail.tileX == entidadTileX && trail.tileZ == entidadTileZ) {
                physEntidad.vida = 0.0f;  // Mata al personaje
            }
        }
    }
}

}


void FisicaSystem::moverEntityPorTeclado(const std::unordered_map<std::string, bool> &inputMap, Entity &player, EntityManager &em){

    auto &fisicaPlayer = em.fisicas.get(player.fisica_key);

    if (inputMap.at("moveRight")){
        fisicaPlayer.x += fisicaPlayer.vx;
    }
    else if (inputMap.at("moveLeft"))
        fisicaPlayer.x -= fisicaPlayer.vx;
    
    if (inputMap.at("moveUp"))
        fisicaPlayer.z -= fisicaPlayer.vz;
    else if (inputMap.at("moveDown"))
        fisicaPlayer.z += fisicaPlayer.vz;
}

// Alinea el movimiento a una cuadrícula
void FisicaSystem::alinearMovimiento(fisicaComponent &fisicas){
    const float tileSize = 2.0f; // Tamaño de cada celda en la cuadrícula
    MiVector3 alignedPosition = alinearAlTile({fisicas.x, fisicas.y, fisicas.z}, tileSize);
    bool isAlignedX = fabs(fisicas.x - alignedPosition.x) < 0.01f;
    bool isAlignedZ = fabs(fisicas.z - alignedPosition.z) < 0.01f;

    if (!isAlignedX && !isAlignedZ){
        if (fabs(fisicas.vx) > fabs(fisicas.vz)){
            fisicas.vz = 0.0f;
        }
        else{
            fisicas.vx = 0.0f;
        }
    }
    if (isAlignedX)
        fisicas.x = alignedPosition.x;
    if (isAlignedZ)
        fisicas.z = alignedPosition.z;
}

// Calcula la posición alineada a la cuadrícula
MiVector3 FisicaSystem::alinearAlTile(const MiVector3 &position, float tileSize){
    return MiVector3{
        static_cast<float>(round(position.x / tileSize) * tileSize),
        position.y,
        static_cast<float>(round(position.z / tileSize) * tileSize)};
}

bool FisicaSystem::checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2){
    return !(box1.max.x < box2.min.x || box1.min.x > box2.max.x ||
             box1.max.y < box2.min.y || box1.min.y > box2.max.y ||
             box1.max.z < box2.min.z || box1.min.z > box2.max.z);
}

MiVector3 FisicaSystem::checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2){
    float distLeft  = std::abs(box1.max.x - box2.min.x);
    float distRight = std::abs(box1.min.x - box2.max.x);
    float distFront = std::abs(box1.min.z - box2.max.z);
    float distBack  = std::abs(box1.max.z - box2.min.z);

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


std::vector<MiVector3> FisicaSystem::getPosicionesCubos(const std::vector<std::vector<int>> &mapMatrix){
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


void FisicaSystem::entidadBloqueCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix){
    auto &npc = em.getEntityOfType(EntityType::NPC);
    auto &fisica = em.fisicas.get(npc.fisica_key);
    irrompibleCollision(em, e, mapMatrix);
    destruibleCollision(em, e);
}


void FisicaSystem::irrompibleCollision(EntityManager &em, Entity &e, const std::vector<std::vector<int>> &mapMatrix){
    auto &player = em.fisicas.get(e.fisica_key);
    BoundingBOX boundingBox = player.boundingBox;
    std::vector<MiVector3> posiciones = getPosicionesCubos(mapMatrix);

    for (const auto &pos : posiciones){
        BoundingBOX cubeBox = {
            {pos.x - 1.0f, pos.y - 1.0f, pos.z - 1.0f},
            {pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f}};

        if (checkBoxesCollision(boundingBox, cubeBox)){
            MiVector3 dirColision = checkCollisionDirection(boundingBox, cubeBox);
            mapCollision(em, e, dirColision.x, dirColision.z);
            break;
        }
    }

}

void FisicaSystem::destruibleCollision(EntityManager &em, Entity &e){
    auto &player = em.fisicas.get(e.fisica_key);
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);

    for (const auto &bloque : bloquesDestruibles){
        auto &physBloque = em.fisicas.get(bloque.fisica_key);
        physBloque.updateBoundingBox();

        if (checkBoxesCollision(player.boundingBox, physBloque.boundingBox)){
            MiVector3 dirColision = checkCollisionDirection(player.boundingBox, physBloque.boundingBox);
            mapCollision(em, e, dirColision.x, dirColision.z);
            break;
        }
    }
}

void FisicaSystem::bombaBloqueRompible(EntityManager &em, const std::vector<std::vector<int>> &mapMatrix, MapSystem &mapSystem) {
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    std::vector<Entity> bloquesAEliminar;

    for (Entity &bomba : bombas) {
        auto &fisicaBomba = em.fisicas.get(bomba.fisica_key);
        auto &bombBomba = em.bombs.get(bomba.bomb_key);

        if (bombBomba.isExploding && !bombBomba.explosionPropagated) {
            bombBomba.explosionPropagated = true;

            // Obtener bloques afectados por la explosión
            std::vector<Entity> bloques = calcularExplosion(em, fisicaBomba, bombBomba, mapMatrix);
            bloquesAEliminar.insert(bloquesAEliminar.end(), bloques.begin(), bloques.end());
        }
    }

    // Procesar bloques eliminados
    for (Entity &bloque : bloquesAEliminar) {
        auto &fisicaBloque = em.fisicas.get(bloque.fisica_key);

        // Convertir coordenadas del bloque en índices de la matriz
        int tileX = static_cast<int>(fisicaBloque.x / 2.0f);
        int tileZ = static_cast<int>(fisicaBloque.z / 2.0f);

        // Verificar si hay un power-up asociado en la matriz
        if (tileZ >= 0 && tileZ < mapMatrix.size() && 
            tileX >= 0 && tileX < mapMatrix[0].size()) {
            int tileValue = mapMatrix[tileZ][tileX];

            if (tileValue >= 100) { // Si hay un power-up (asumiendo valores >= 100)
                int powerUpType = tileValue - 100;

                // Crear entidad POWERUP
                Entity &powerUp = em.createEntity(EntityType::POWERUP);
                fisicaComponent fisicaPowerUp{fisicaBloque.x, fisicaBloque.y, fisicaBloque.z};
                powerUpComponent powerUpComp{static_cast<PowerUpType>(powerUpType)};
                renderComponent renderPowerUp{1.0f, MiColor{60, 30, 255, 255}};
                soundComponent soundPowerUp{};
                bombaComponent bombaPowerUp{};
                iaComponent    pwuptieneBT{false};
                em.createEntityComponents(powerUp, fisicaPowerUp, renderPowerUp, powerUpComp, soundPowerUp, bombaPowerUp, pwuptieneBT);

                
            }
            if(tileValue>=100)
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



std::vector<MiVector3> FisicaSystem::getGridCoordinates(){
    float tileSize = 2.0f;
    int gridWidth = 13;
    int gridHeight = 11;

    float startX = 1.0f;
    float startZ = 1.0f;

    std::vector<MiVector3> gridCoordinates;

    for (int z = 0; z < gridHeight; z++){
        
        for (int x = 0; x < gridWidth; x++){
            float coordX = startX + (x * tileSize) + (tileSize * 0.5f);
            float coordZ = startZ + (z * tileSize) + (tileSize * 0.5f);
            gridCoordinates.push_back(MiVector3{coordX, 0.0f, coordZ});
        }
    }

    return gridCoordinates;
}

void FisicaSystem::mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ){
    auto &fisicas = em.fisicas.get(player.fisica_key);
    std::vector<MiVector3> gridCoordinates = getGridCoordinates();

    MiVector3 closestCell = gridCoordinates[0];
    float minDistance = std::numeric_limits<float>::max();

    for (const auto &cell : gridCoordinates){
        float distance = std::pow(fisicas.x - cell.x, 2) + std::pow(fisicas.z - cell.z, 2);

        if (distance < minDistance){
            minDistance = distance;
            closestCell = cell;
        }
    }

    if (dirColisionX != 0.0f){
        fisicas.x = closestCell.x;
    }
    if (dirColisionZ != 0.0f){
        fisicas.z = closestCell.z;
    }
}



/*****************************************************************************************/
/*                            Colisiones con la explosión                                */
/*****************************************************************************************/
std::vector<Entity> FisicaSystem::calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS, const std::vector<std::vector<int>> &mapMatrix) {
    std::vector<Entity> bloquesAEliminar;
    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos(mapMatrix);
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    float tileSize = 2.0f;
    int range = bombaPOS.expRange;

    std::vector<std::pair<int, int>> direcciones = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    for (auto [dx, dz] : direcciones) {
        for (int step = 1; step <= range; step++) {
            int checkX = (int)round(bomba.x / tileSize) + dx * step;
            int checkZ = (int)round(bomba.z / tileSize) + dz * step;

            if (calcularExplosionConIrrompible(checkX, checkZ, posicionesIrrompibles, tileSize)) break;
            if (calcularExplosionConDestruible(checkX, checkZ, bloquesDestruibles, bloquesAEliminar, em, tileSize)) break;

            // Agregar rastro de explosión
            explosionTrails.push_back({bombaPOS.explosionDuration, checkX, checkZ});
        }
    }
    return bloquesAEliminar;
}

bool FisicaSystem::calcularExplosionConIrrompible(int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize) {
    for (const MiVector3 &pos : posicionesIrrompibles) {
        int irrompibleTileX = (int)(round(pos.x / tileSize));
        int irrompibleTileZ = (int)(round(pos.z / tileSize));
        if (checkX == irrompibleTileX && checkZ == irrompibleTileZ) {
            return true;
        }
    }
    return false;
}

bool FisicaSystem::calcularExplosionConDestruible(int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager &em, float tileSize) {
    for (Entity &destruible : bloquesDestruibles) {
        auto &physBloque = em.fisicas.get(destruible.fisica_key);
        int destruibleTileX = (int)(round(physBloque.x / tileSize));
        int destruibleTileZ = (int)(round(physBloque.z / tileSize));
        if (checkX == destruibleTileX && checkZ == destruibleTileZ) {
            bloquesAEliminar.push_back(destruible);
            return true;
        }
    }
    return false;
}

bool FisicaSystem::calcularExplosionConBomba(int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize) {
    for (Entity &bombaEntidad : bombas) {
        auto &physBomba = em.fisicas.get(bombaEntidad.fisica_key);
        auto &bombBomba = em.bombs.get(bombaEntidad.bomb_key);
        int bombaTileX = (int)(round(physBomba.x / tileSize));
        int bombaTileZ = (int)(round(physBomba.z / tileSize));
        if (checkX == bombaTileX && checkZ == bombaTileZ) {
            if (!bombBomba.isExploding) {
                bombBomba.isExploding = true;
                bombBomba.lifetime = bombBomba.explosionDuration;
            }
            return true;
        }
    }
    return false;
}

bool FisicaSystem::calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize) {
    for (Entity &entidad : em.getEntities()) {
        if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC) {
            auto &physEntidad = em.fisicas.get(entidad.fisica_key);
            int entidadTileX = (int)(round(physEntidad.x / tileSize));
            int entidadTileZ = (int)(round(physEntidad.z / tileSize));

            if (checkX == entidadTileX && checkZ == entidadTileZ) {
                physEntidad.vida = 0.0f;  // Mata al personaje
                return true;
            }
        }
    }

    // Comprobar si la posición está dentro de un rastro de explosión
    for (const auto &trail : explosionTrails) {
        if (trail.tileX == checkX && trail.tileZ == checkZ) {
            return true;  // Devuelve true para detener la propagación si es necesario
        }
    }

    return false;
}



void FisicaSystem::updateExplosionTrails(float deltaTime) {
    explosionTrails.erase(
        std::remove_if(explosionTrails.begin(), explosionTrails.end(), [deltaTime](ExplosionTrail &trail) {
            trail.remainingTime -= deltaTime;
            return trail.remainingTime <= 0;
        }),
        explosionTrails.end());
}


/****************************************************************************************************/
/****************************************************************************************************/
void FisicaSystem::collisionPersonajePowerUp(EntityManager &em, Entity &e, GameplaySystem &gameplay){
    auto &jugador = em.fisicas.get(e.fisica_key);
    auto &jugadorPW = em.powerUps.get(e.powerUp_key);
    
    for (Entity &entidad : em.getEntities()){

        if(entidad.type == EntityType::POWERUP){
            auto &powerupFisicas = em.fisicas.get(entidad.fisica_key);
            auto &powerup = em.powerUps.get(entidad.powerUp_key);
            powerupFisicas.updateBoundingBox();

            if(checkBoxesCollision(jugador.boundingBox, powerupFisicas.boundingBox)){
                //Se le añade el powerUp al jugador, se le aplica y se borra
                jugadorPW.collectedPowerUps.push_back(powerup.type);
                gameplay.aplicarPowerUp(e, powerup.type);
                em.eraseEntity(entidad.id);
            }
        }
    }
}


void FisicaSystem::collisionPersonajeBomba(EntityManager &em, Entity &e, MapSystem &mapSystem) {
    auto &jugadorFisicas = em.fisicas.get(e.fisica_key);

    for (Entity &entidad : em.getEntities()) {
        if (entidad.type == EntityType::BOMBA) {
            auto &bombaFisica = em.fisicas.get(entidad.fisica_key);

            bombaFisica.updateBoundingBox();

            // Comprobar si el jugador colisiona con la bomba
            bool colisiona = checkBoxesCollision(bombaFisica.boundingBox, jugadorFisicas.boundingBox);

            if (!bombaFisica.encimaBomba) {
                // Activar la bomba solo si el jugador ya no está colisionando
                if (!colisiona) {
                    bombaFisica.encimaBomba = true;
                }
                continue; // Ignorar colisiones mientras no esté activa
            }

            // Si el personaje colisona con la boma y tiene el powerUp de empujar bombas
            if (colisiona && jugadorFisicas.canPushBombs) {
                // Detectar la dirección de la colisión
                MiVector3 direccionEnLaQueChoca = checkCollisionDirection(bombaFisica.boundingBox, jugadorFisicas.boundingBox);
                empujarBomba(em, entidad, direccionEnLaQueChoca, mapSystem);
                
            }
        }
    }
}

/*

    INPUT: EntityManager, la bomba que es empujada, la dirección en la que le chocan a la bomba
*/
void FisicaSystem::empujarBomba(EntityManager &em, Entity &bomba, MiVector3 &direccionEnLaQueChoca, MapSystem &mapSystem) {
    auto &bombaFisica = em.fisicas.get(bomba.fisica_key);

    // Obtener todos los elementos que podrían colisionar
    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos(mapSystem.getMap());
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    std::vector<Entity> otrasBombas = em.getEntitiesByType(EntityType::BOMBA);

    float tileSize = 2.0f;
    int maxSteps = 100; // Límite de pasos para evitar bucles infinitos
    int stepCount = 0;

    while (stepCount < maxSteps) {
        stepCount++;

        // Calcular la nueva posición tentativa de la bomba
        int nuevoTileX = (int)(round(bombaFisica.x / tileSize)) + (int)direccionEnLaQueChoca.x;
        int nuevoTileZ = (int)(round(bombaFisica.z / tileSize)) + (int)direccionEnLaQueChoca.z;

        // Verificar colisión con bloques irrompibles
        bool colisiona = false;
        for (const auto &pos : posicionesIrrompibles) {
            int irrompibleTileX = (int)(round(pos.x / tileSize));
            int irrompibleTileZ = (int)(round(pos.z / tileSize));
            if (nuevoTileX == irrompibleTileX && nuevoTileZ == irrompibleTileZ) {
                colisiona = true;
                break;
            }
        }

        // Verificar colisión con bloques destruibles
        for (const auto &bloque : bloquesDestruibles) {
            auto &bloqueFisica = em.fisicas.get(bloque.fisica_key);
            int bloqueTileX = (int)(round(bloqueFisica.x / tileSize));
            int bloqueTileZ = (int)(round(bloqueFisica.z / tileSize));
            if (nuevoTileX == bloqueTileX && nuevoTileZ == bloqueTileZ) {
                colisiona = true;
                break;
            }
        }

        // Verificar colisión con otras bombas
        for (const auto &otraBomba : otrasBombas) {
            if (otraBomba.id == bomba.id) continue; // Ignorar la misma bomba
            auto &otraBombaFisica = em.fisicas.get(otraBomba.fisica_key);
            int otraBombaTileX = (int)(round(otraBombaFisica.x / tileSize));
            int otraBombaTileZ = (int)(round(otraBombaFisica.z / tileSize));
            if (nuevoTileX == otraBombaTileX && nuevoTileZ == otraBombaTileZ) {
                colisiona = true;
                break;
            }
        }

        // Detener el movimiento si hay colisión
        if (colisiona) {
            break;
        }

        // Mover la bomba a la nueva posición
        bombaFisica.x = nuevoTileX * tileSize;
        bombaFisica.z = nuevoTileZ * tileSize;
    }

    // Alinear la bomba a la cuadrícula tras el último movimiento
    alinearMovimiento(bombaFisica);
}


void FisicaSystem::saveIaSystem(IASystem& iaSystem) {
    this->iaSystem = iaSystem;
}