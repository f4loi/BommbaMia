#include "ExplosionController.h"
#include "MapSystem.h"
#include "../utils/Const.h"
#include <string>
#include <iostream>
#include <algorithm>
#include <cmath>
#include "../../ENGINES/GraphicEngine/motorGrafico.h"


/*
    Maneja la explosión de una bomba y su efecto en bloques destructibles.
    INPUT: EntityManager, MapSystem (sistema para manejar el mapa)
    OUTPUT: nada
*/
void ExplosionController::bombaBloqueRompible(EntityManager &em,  MapSystem &mapSystem){
    const auto &mapMatrix = mapSystem.getMap();
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    std::vector<Entity> bloquesAEliminar;

    for (Entity &bomba : bombas){
        auto &fisicaBomba = em.fisicas.get(bomba.fisica_key);
        auto &bombBomba = em.bombs.get(bomba.bomb_key);

        if (bombBomba.isExploding && !bombBomba.explosionPropagated){
            bombBomba.explosionPropagated = true;

            // Obtener bloques afectados por la explosión
            std::vector<Entity> bloques = calcularExplosion(em, fisicaBomba, bombBomba, mapSystem);
            bloquesAEliminar.insert(bloquesAEliminar.end(), bloques.begin(), bloques.end());
        }
    }

    // Procesar bloques eliminados
    for (Entity &bloque : bloquesAEliminar){
        auto &fisicaBloque = em.fisicas.get(bloque.fisica_key);
        auto &render = em.renders.get(bloque.render_key);

        // Convertir coordenadas del bloque en índices de la matriz
        int tileX = static_cast<int>(fisicaBloque.x / 2.0f);
        int tileZ = static_cast<int>(fisicaBloque.z / 2.0f);

        // Verificar si hay un power-up asociado en la matriz
        if (tileZ >= 0 && tileZ < mapMatrix.size() && tileX >= 0 && tileX < mapMatrix[0].size()){
            
            int tileValue = mapMatrix[tileZ][tileX];
            procesarPowerUp(tileValue, tileX, tileZ, fisicaBloque, em, mapSystem);
        }

        //Lo borro del arbol del motor grafico
        ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
        motorRaylib.getMotorDeJuego().EliminarPersonaje(render.SusDatosEnElArbol);
        // Eliminar el bloque de la entidad manager
        em.eraseEntity(bloque.id);
        iaSystem->agregarNodo(tileZ, tileX);
    }
}


/*
    Crea el power-up en la posicion correspondiente.
    INPUT: EntityManager, MapSystem (sistema para manejar el mapa)
    OUTPUT: nada
*/
void ExplosionController::procesarPowerUp(int tileValue, int tileX, int tileZ, const fisicaComponent &fisicaBloque, EntityManager &em, MapSystem &mapSystem)
{
    if (tileValue >= 100)
    {
        int powerUpType = tileValue - 100;

        // Crear entidad POWERUP
        Entity &powerUp = em.createEntity(EntityType::POWERUP);
        fisicaComponent fisicaPowerUp{fisicaBloque.x, fisicaBloque.y, fisicaBloque.z};
        powerUpComponent powerUpComp{static_cast<PowerUpType>(powerUpType)};
        renderComponent renderPowerUp{1.0f, MiColor{60, 30, 255, 255}};
        soundComponent soundPowerUp{};
        bombaComponent bombaPowerUp{};
        iaComponent pwuptieneBT{false};
        buttonComponent buttonPowerUp{};
        em.createEntityComponents(powerUp, fisicaPowerUp, renderPowerUp, powerUpComp, soundPowerUp, bombaPowerUp, pwuptieneBT, buttonPowerUp);

        // Actualizar la matriz del mapa con el tipo de power-up
        iaSystem->getGrafo().actualizarZonaInfluencia(tileZ, tileX, mapSystem.getMap(), true);
        mapSystem.setTile(tileX, tileZ, powerUpType);
    }
    else
    {
        // Actualizar la matriz del mapa como bloque vacío
        mapSystem.setTile(tileX, tileZ, 0);
    }
}



/*
    Verifica si la explosión de la bomba choca con un bloque irrompible.
    INPUT: int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize
    OUTPUT: bool (true si hay colisión con un bloque irrompible, false en caso contrario)
*/
bool ExplosionController::calcularExplosionConIrrompible(int checkX, int checkZ, const std::vector<MiVector3> &posicionesIrrompibles, float tileSize)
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


bool ExplosionController::calcularExplosionConDestruible(int checkX, int checkZ, std::vector<Entity> &bloquesDestruibles, std::vector<Entity> &bloquesAEliminar, EntityManager &em, float tileSize, bombaComponent &bombaPOS)
{
    for (Entity &destruible : bloquesDestruibles)
    {
        auto &physBloque = em.fisicas.get(destruible.fisica_key);
        int destruibleTileX = (int)(round(physBloque.x / tileSize));
        int destruibleTileZ = (int)(round(physBloque.z / tileSize));
        
        if (checkX == destruibleTileX && checkZ == destruibleTileZ)
        {
            // Añadir el rastro de explosión a la bomba correspondiente
            bombaPOS.explosionRastros.push_back({bombaPOS.explosionDuration, checkX, checkZ});
            
            // Agregar el bloque destruible a la lista de eliminación
            bloquesAEliminar.push_back(destruible);
            
            return true; // Bloque destruible encontrado, detener propagación
        }
    }
    return false;
}



/*
    Actualiza la duración de los rastros de explosión, eliminando aquellos cuya duración ha acabado.
    INPUT: float deltaTime
    OUTPUT: Nada
*/
void ExplosionController::actualizarExplosionRastro(float deltaTime, EntityManager &em, MapSystem &mapSystem) {
    for (Entity &bomba : em.getEntitiesByType(EntityType::BOMBA)) {
        auto &bombaComp = em.bombs.get(bomba.bomb_key);

        bombaComp.explosionRastros.erase(
            std::remove_if(
                bombaComp.explosionRastros.begin(),
                bombaComp.explosionRastros.end(),
                [this, &mapSystem, deltaTime](ExplosionRastro &rastro) {
                    rastro.remainingTime -= deltaTime;
                    if (rastro.remainingTime <= 0) {
                        if(mapSystem.getTile(rastro.tileX, rastro.tileZ) < 10){
                            iaSystem->getGrafo().actualizarZonaInfluencia(rastro.tileZ, rastro.tileX, mapSystem.getMap(), false);
                            mapSystem.setTile(rastro.tileX, rastro.tileZ, 0); // Restaurar casilla a 0
                            return true;
                        }
                    }
                    return false;
                }),
            bombaComp.explosionRastros.end());
    }
}


/*
    Maneja las colisiones entre los personajes y los rastros de explosión, eliminando las entidades afectadas
    INPUT: EntityManager
    OUTPUT: Nada
*/
void ExplosionController::collisionPersonajeRastroExplosion(EntityManager &em, MapSystem &mapSystem) {
    for (Entity &bomba : em.getEntitiesByType(EntityType::BOMBA)) {
        auto &bombaComp = em.bombs.get(bomba.bomb_key);

        for (const auto &rastro : bombaComp.explosionRastros) {
            for (Entity &entidad : em.getEntities()) {
                if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC) {
                    auto &physEntidad = em.fisicas.get(entidad.fisica_key);
                    int entidadTileX = static_cast<int>(round(physEntidad.x / 2.0f));
                    int entidadTileZ = static_cast<int>(round(physEntidad.z / 2.0f));

                    if (rastro.tileX == entidadTileX && rastro.tileZ == entidadTileZ) {
                        for (const auto &r : bombaComp.explosionRastros) {
                            mapSystem.setTile(r.tileX, r.tileZ, 0); // Limpia cada casilla afectada
                        }
                        physEntidad.vida = -2.0f; // Mata al personaje
                        return;
                    }
                }
            }
        }
    }
}


/*
    Obtiene las posiciones de los cubos irrompibles según la matriz (en la matriz estos bloques son el '1')
    INPUT: MapSystem &mapSystem
    OUTPUT: std::vector<MiVector3> (vector con las posiciones de los cubos)
*/
std::vector<MiVector3> ExplosionController::getPosicionesCubos(MapSystem &mapSystem){
    const auto &mapMatrix = mapSystem.getMap();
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
    Calcula la explosión de las bombas y encuentra los bloques afectados para parar la propagacioón (rompibles e irrompibles).
    INPUT: EntityManager, fisicaComponent &bomba, bombaComponent &bombaPOS, MapSystem &mapSystem
    OUTPUT: std::vector<Entity> (bloques afectados por la explosión)
*/
std::vector<Entity> ExplosionController::calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaComp, MapSystem &mapSystem) {
    
    std::vector<Entity> bloquesAEliminar;
    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos(mapSystem);
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);

    auto entidadbomba = em.getEntity(bombaComp.ownerId);
    auto &bombaCMPentidad = em.bombs.get(entidadbomba.bomb_key);

    float tileSize = 2.0f;
    int range = bombaComp.expRange;

    //Añado el tile donde coloco la bomba a la lista de explosionRastros.
    bombaComp.explosionRastros.push_back({bombaComp.explosionDuration, bomba.tileX, bomba.tileZ});

    std::vector<std::pair<int, int>> direcciones = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    for (auto [dx, dz] : direcciones) {
        for (int step = 1; step <= range; step++) {
            int checkX = (int)round(bomba.x / tileSize) + dx * step;
            int checkZ = (int)round(bomba.z / tileSize) + dz * step;

            // Verificar colisiones
            if (calcularExplosionConIrrompible(checkX, checkZ, posicionesIrrompibles, tileSize)) break;
            if (calcularExplosionConDestruible(checkX, checkZ, bloquesDestruibles, bloquesAEliminar, em, tileSize, bombaComp)) break;
            if(calcularExplosionConBomba(checkX, checkZ, em, tileSize)) break;

            // Si no hay colisión, añadir rastro a la bomba actual
            bombaComp.explosionRastros.push_back({bombaComp.explosionDuration, checkX, checkZ});

            if(mapSystem.getTile(checkX, checkZ) < 10){
                iaSystem->getGrafo().actualizarZonaInfluencia(checkZ,checkX, mapSystem.getMap(), true);
                mapSystem.setTile(checkX, checkZ, FUEGO);                
                mapSystem.setTileColor(checkX, checkZ, bombaCMPentidad.pinturaId);
            }
            
        }
    }

    return bloquesAEliminar;
}


/*
    Calcula si la explosión de una bomba choca con otra bomba
    INPUT: int checkX, int checkZ, std::vector<Entity> &bombas, EntityManager &em, float tileSize
    OUTPUT: bool (true si hay una bomba en explosión en esa posición, false en caso contrario)
*/
bool ExplosionController::calcularExplosionConBomba(int checkX, int checkZ, EntityManager &em, float tileSize){
    
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    for (Entity &bombaEntidad : bombas){
        auto &physBomba = em.fisicas.get(bombaEntidad.fisica_key);
        auto &bombBomba = em.bombs.get(bombaEntidad.bomb_key);
        int bombaTileX = (int)(round(physBomba.x / tileSize));
        int bombaTileZ = (int)(round(physBomba.z / tileSize));

        if (checkX == bombaTileX && checkZ == bombaTileZ){
            if (!bombBomba.isExploding){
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
bool ExplosionController::calcularExplosionConPersonajes(int checkX, int checkZ, EntityManager &em, float tileSize) {
    for (Entity &bomba : em.getEntitiesByType(EntityType::BOMBA)) {
        auto &bombaComp = em.bombs.get(bomba.bomb_key);

        for (const auto &rastro : bombaComp.explosionRastros) {
            if (rastro.tileX == checkX && rastro.tileZ == checkZ) {
                return true; // Colisión con rastro de explosión
            }
        }
    }
    return false; // No colisión
}


void ExplosionController::saveIaSystem(IASystem &ia)
{
    this->iaSystem = &ia;
}