#include "CollisionController.h"
#include <string>
#include <iostream>
#include <algorithm>
#include <cmath>
#include "MapSystem.h"
#include "GameplaySystem.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h"


/*
    Verifica si dos cajas delimitadoras están colisionando
    INPUT: BoundingBOX, BoundingBOX
    OUTPUT: bool (true si colisionan, false si no)
*/
bool CollisionController::checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2){
    return !(box1.max.x < box2.min.x || box1.min.x > box2.max.x ||
             box1.max.y < box2.min.y || box1.min.y > box2.max.y ||
             box1.max.z < box2.min.z || box1.min.z > box2.max.z);
}



/*
    Verifica la dirección de colisión entre dos BoundingBOX
    INPUT: BoundingBOX, BoundingBOX
    OUTPUT: MiVector3 (dirección de la colisión)
*/
MiVector3 CollisionController::checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2)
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
    Este metodo llama a las funciones que comprueban si hay colisión con los bloques irrompibles y destruibles.
    INPUT: Entity, EntityManager, mapsystem
    OUTPUT: true  -> si colisiona
            false -> si no colisiona
*/
bool CollisionController::collisionConBloques(Entity &e, EntityManager &em, MapSystem &mapSystem){
    
    auto &player = em.fisicas.get(e.fisica_key);

    if (irrompibleCollision(player.siguienteBB, mapSystem))
        return true;

    if (destruibleCollision(player.siguienteBB, em))
        return true;

    if (bombPlayerCollision(e, em, mapSystem))
        return true;

    return false; // Si pasa todos los chequeos, no colisiona
}

/*
    Este metodo llama a las funciones que comprueban si hay colisión con los bloques irrompibles y destruibles.
    INPUT: BoudingBOX, EntityManager, mapsystem
    OUTPUT: true  -> si colisiona
            false -> si no colisiona
*/
bool CollisionController::collisionConBloques(BoundingBOX bb, EntityManager &em, MapSystem &mapSystem){

    if (irrompibleCollision(bb, mapSystem))
        return true;

    if (destruibleCollision(bb, em))
        return true;

    // if (bombPlayerCollision(bb, em))
    //     return true;
        
    return false; // Si pasa todos los chequeos, no colisiona
}



/*
    Maneja las colisiones entre una boundingBOX y los bloques irrompibles.
    INPUT: BoundingBOX, MapSystem &mapSystem
    OUTPUT: true -> si colisiona
            false -> si no colisiona
*/
bool CollisionController::irrompibleCollision(BoundingBOX &playerBB, MapSystem &mapSystem)
{
    std::vector<MiVector3> posiciones = getPosicionesCubos(mapSystem);

    for (const auto &pos : posiciones)
    {
        BoundingBOX cubeBox {
            {pos.x - 1.0f, pos.y - 1.0f, pos.z - 1.0f},
            {pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f}
        };

        if (checkBoxesCollision(playerBB, cubeBox)) {
            return true;
        }
    }
    // Si no se colisiona con ninguno, devolvemos false
    return false;
}


/*
    Maneja las colisiones entre una boundingBox y bloques destruibles.
    INPUT: BoudingBOX, EntityManage
    OUTPUT: nada
*/
bool CollisionController::destruibleCollision(BoundingBOX &playerBB, EntityManager &em)
{
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);

    for (auto &bloque : bloquesDestruibles)
    {
        auto &physBloque = em.fisicas.get(bloque.fisica_key);
        physBloque.updateBoundingBox();  // Aseguramos que su BB está actualizado

        if (checkBoxesCollision(playerBB, physBloque.boundingBox)) {
            return true; // colisión => true
        }
    }
    return false; // sin colisión => false
}

/*
    Este metodo maneja la colisión entre el jugador y los límites del mapa.
    INPUT: EntityManager, Entity, MapSystem
    OUTPUT: true  -> si colisiona
            false -> si no colisiona
*/
bool CollisionController::collisionConBordes(EntityManager& em, Entity &e, MapSystem &mapSystem){
    
    auto &player = em.fisicas.get(e.fisica_key);

    std::vector<MiVector3> bordes = getPosicionesCubosBordes(mapSystem);

    for (const auto &pos : bordes)
    {
        BoundingBOX cubeBox {
            {pos.x - 1.0f, pos.y - 1.0f, pos.z - 1.0f},
            {pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f}
        };

        if (checkBoxesCollision(player.siguienteBB, cubeBox)) {
            return true;
        }
    }
    //Si no se colisiona con ninguno, devolvemos false
    return false;

}


/*
    Este metodo maneja la colisión entre el jugador y las bombas.
    INPUT: BoudingBOX, EntityManager
    OUTPUT: nada
*/
bool CollisionController::bombPlayerCollision(Entity &player, EntityManager &em, MapSystem &mapSystem){
    auto &playerFisica = em.fisicas.get(player.fisica_key);

    for (Entity &entidad : em.getEntities()) {
        if (entidad.type != EntityType::BOMBA) continue;
        auto &bombaFisica = em.fisicas.get(entidad.fisica_key);
        bombaFisica.updateBoundingBox();

        if (!bombaFisica.encimaBomba) {
            int ownerId = em.bombs.get(entidad.bomb_key).ownerId;
            Entity& p = em.getEntity(ownerId);
            auto &pFisicas = em.fisicas.get(p.fisica_key);
            if (!checkBoxesCollision(pFisicas.siguienteBB, bombaFisica.boundingBox)) {
                bombaFisica.encimaBomba = true;
                pFisicas.chocadoConBomba = false;
            }
            continue;
        }

        if (checkBoxesCollision(playerFisica.siguienteBB, bombaFisica.boundingBox)) {
            playerFisica.chocadoConBomba = true;
            if (playerFisica.canPushBombs) {
                MiVector3 dir = checkCollisionDirection(bombaFisica.boundingBox, playerFisica.siguienteBB);
                empujarBomba(em, entidad, dir, mapSystem);
            }
            return true;
        }
    }

    playerFisica.chocadoConBomba = false;
    return false;
}



/*
    Obtiene las posiciones de los cubos irrompibles según la matriz (en la matriz estos bloques son el '1')
    INPUT: MapSystem &mapSystem
    OUTPUT: std::vector<MiVector3> (vector con las posiciones de los cubos)
*/
std::vector<MiVector3> CollisionController::getPosicionesCubos(MapSystem &mapSystem){
    const auto &mapMatrix = mapSystem.getMap();
    std::vector<MiVector3> posiciones;

    //cuadrícula
    float tileSize = 2.0f;

    //recorro la matriz para obtener posiciones de cubos (valor 1)
    for (int i=0; i<mapMatrix.size(); i++){ //filas

        for (int j=0; j<mapMatrix[i].size(); j++){ //columnas

            if (mapMatrix[i][j] == 1){ //cubos no destructibles
                MiVector3 cubePos = {j * tileSize, 0.0f, i * tileSize};
                posiciones.push_back(cubePos);
            }
        }
    }
    return posiciones;
}



std::vector<MiVector3> CollisionController::getPosicionesCubosBordes(MapSystem &mapSystem){
    const auto &mapMatrix = mapSystem.getMap();
    
    std::vector<MiVector3> bordes;
    float tileSize = 2.0f;
    int filas = mapMatrix.size();
    int columnas = mapMatrix[0].size();

    //recorro la matriz
    for(int i=0; i<filas; i++){
        for(int j=0; j<columnas; j++){
            if (i == 0 || i == filas - 1 || j == 0 || j == columnas - 1){  //si es borde
                MiVector3 cubePos = { j * tileSize, 0.0f, i * tileSize };
                bordes.push_back(cubePos);
            }
        }
    }
    return bordes;
}




void CollisionController::recogerPowerUp(EntityManager &em, GameplaySystem &gameplaySystem, MapSystem &mapsystem, std::vector<Entity>& players){
    //Recoger el PLAYER el powerup
    for(auto &player : players)
    {
        collisionPersonajePowerUp(em, player, gameplaySystem, mapsystem);
    }
    

    //Recoger los NPCs el powerup
    for(auto& npc : em.getEntitiesByType(EntityType::NPC)){
        collisionPersonajePowerUp(em, npc, gameplaySystem, mapsystem);
    }
}


/*
    Verifica si una entidad (el PLAYER) colisiona con algún power-up y se le aplica ese power-up.
    INPUT: EntityManager, Entity, GameplaySystem
    OUTPUT: Nada
*/
void CollisionController::collisionPersonajePowerUp(EntityManager &em, Entity &e, GameplaySystem &gameplay, MapSystem &mapSystem)
{
    auto &jugador = em.fisicas.get(e.fisica_key);
    auto &jugadorPW = em.powerUps.get(e.powerUp_key);

    if(!jugador.estaMuerto && !jugador.esFantasma){
        for (Entity &entidad : em.getEntities()){

            if (entidad.type == EntityType::POWERUP){
                auto &powerupFisicas = em.fisicas.get(entidad.fisica_key);
                auto &powerup = em.powerUps.get(entidad.powerUp_key);
                auto &render = em.renders.get(entidad.render_key);
                powerupFisicas.updateBoundingBox();

                if (checkBoxesCollision(jugador.boundingBox, powerupFisicas.boundingBox)){
                    int tileX = static_cast<int>(round(powerupFisicas.x / 2.0f));
                    int tileZ = static_cast<int>(round(powerupFisicas.z / 2.0f));
                    // Se le añade el powerUp al jugador, se le aplica y se borra
                    jugadorPW.collectedPowerUps.push_back(powerup.type);
                    gameplay.aplicarPowerUp(e, powerup.type);

                    //Lo borro del arbol del motor grafico
                    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(1280, 720, "BommbaMia");
                    motorRaylib.getMotorDeJuego().EliminarPersonaje(render.SusDatosEnElArbol);
                    em.eraseEntity(entidad.id);

                    iaComponent->getGrafo().actualizarZonaInfluencia(tileZ,tileX, mapSystem.getMap(), false);
                    mapSystem.setTile(tileX, tileZ, 0);
                }
            }
        }
    }
}



/*
    Empuja una bomba en una dirección hasta que se detecta una colisión o se alcanza un límite de pasos.
    INPUT: EntityManager, la bomba que es empujada, la dirección en la que le chocan a la bomba
    OUTPUT: Nada
*/
void CollisionController::empujarBomba(EntityManager &em, Entity &bomba, MiVector3 &direccionEnLaQueChoca, MapSystem &mapSystem)
{
    auto &bombaFisica = em.fisicas.get(bomba.fisica_key);
    auto &bombComp = em.bombs.get(bomba.bomb_key);

    std::vector<MiVector3> posicionesIrrompibles = getPosicionesCubos(mapSystem);
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    std::vector<Entity> otrasBombas = em.getEntitiesByType(EntityType::BOMBA);

    float tileSize = 2.0f;
    int maxSteps = 100; //Límite de pasos para evitar bucles infinitos
    int stepCount = 0;

    //almacenar la última posición
    int ultimoTileX = (int)(round(bombaFisica.x / tileSize));
    int ultimoTileZ = (int)(round(bombaFisica.z / tileSize));

    int tileOriginalX = ultimoTileX;
    int tileOriginalZ = ultimoTileZ;

    while (stepCount < maxSteps)
    {
        stepCount++;

        //Calcular la nueva posición de la bomba
        int nuevoTileX = ultimoTileX + (int)direccionEnLaQueChoca.x;
        int nuevoTileZ = ultimoTileZ + (int)direccionEnLaQueChoca.z;

        //Comprobar las colisiones con los bloques irrmpibles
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

        //Comprobar las colisiones con los bloques destruibles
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

        for (const auto &otraBomba : otrasBombas)
        {
            if (otraBomba.id == bomba.id)
                continue;
            auto &otraBombaFisica = em.fisicas.get(otraBomba.fisica_key);
            int otraBombaTileX = (int)(round(otraBombaFisica.x / tileSize));
            int otraBombaTileZ = (int)(round(otraBombaFisica.z / tileSize));
            if (nuevoTileX == otraBombaTileX && nuevoTileZ == otraBombaTileZ)
            {
                colisiona = true;
                break;
            }
        }

        if (colisiona)
        {
            break;
        }

        ultimoTileX = nuevoTileX;
        ultimoTileZ = nuevoTileZ;
    }

    bombaFisica.x = ultimoTileX * tileSize;
    bombaFisica.z = ultimoTileZ * tileSize;
    bombaFisica.updateBoundingBox();


    bombaFisica.tileX = (int)(round(bombaFisica.x / tileSize));
    bombaFisica.tileZ = (int)(round(bombaFisica.z / tileSize));


    mapSystem.setTile( bombaFisica.tileX, bombaFisica.tileZ, 7);
    mapSystem.setTile(tileOriginalX, tileOriginalZ, 0);

}