#include "fisicas.h"

void Physics::update(EntityManager &em){
    Entity& player = em.getEntityOfType(EntityType::PLAYER);
    auto &fisicasPlayer = em.fisicas.get(player.fisica_key); // obtengo los componentes fisicos de la entidad (PLAYER)
    auto &bombPlayer = em.bombs.get(player.bomb_key); // obtengo los componentes fisicos de la entidad (PLAYER)
    fisicasPlayer.updateBoundingBox();

    Entity& npc = em.getEntityOfType(EntityType::NPC);
    auto &fisicasNPC = em.fisicas.get(npc.fisica_key); // obtengo los componentes fisicos de la entidad (PLAYER)
    fisicasNPC.updateBoundingBox();

    //alinearMovimiento(fisicasPlayer);

    irrompibleCollision(em, player);
    destruibleCollision(em, player);

    irrompibleCollision(em, npc);
    destruibleCollision(em, npc);

    bombaBloqueRompible(em);

    //Si la bomba no esta explotando, reseteo explosionPropagated
    if (!bombPlayer.isExploding) {
        bombPlayer.explosionPropagated = false;
    }
}


/*
    Maneja el movimiento de la entidad y prioriza un eje si hay un vector diagonal
    INPUT: fisicaComponent
    Output: nada
*/
void Physics::alinearMovimiento(fisicaComponent &fisicas) {
    const float tileSize = 2.0f;

    Vector3 alignedPosition = alinearAlTile({fisicas.x, fisicas.y, fisicas.z}, tileSize);

    // Detectar si estamos alineados
    bool isAlignedX = fabs(fisicas.x - alignedPosition.x) < 0.01f;
    bool isAlignedZ = fabs(fisicas.z - alignedPosition.z) < 0.01f;

    // si no está completamente alineados
    if (!isAlignedX && !isAlignedZ) {
        if (fabs(fisicas.vx) > fabs(fisicas.vz)) {
            // Priorizar movimiento en X
            fisicas.vz = 00.0f;
        } else {
            // Priorizar movimiento en Z
            fisicas.vx = 0.0f;
        }
    }

    // Alinear completamente si estamos cerca del centro
    if (isAlignedX) fisicas.x = alignedPosition.x;
    if (isAlignedZ) fisicas.z = alignedPosition.z;
}



/*
    Toma la posicion de la entidad y redondea la posicion en los ejes x, z
    INPUT: const Vector3, float
    OUTPUT: Vector3
*/
Vector3 Physics::alinearAlTile(const Vector3& position, float tileSize) {
    return Vector3{
        static_cast<float>(round(position.x / tileSize) * tileSize),
        position.y,
        static_cast<float>(round(position.z / tileSize) * tileSize)
    };
}




/*
    Metodo que comprueba si hay colisiones entre dos BoundingBOX
    INPUT: las dos BoudningBOX que queremos ver si colisionan
    OUTPUT: true -> colisionan
            false-> NO colisionan
*/
bool Physics::checkBoxesCollision(BoundingBOX& box1, BoundingBOX& box2){

    if (box1.max.x < box2.min.x || box1.min.x > box2.max.x) {
        return false;
    }
    if (box1.max.y < box2.min.y || box1.min.y > box2.max.y) {
        return false;
    }
    if (box1.max.z < box2.min.z || box1.min.z > box2.max.z) {
        return false;
    }
    return true;
}


/*
    Metodo que calcula la dirección de la colisión entre dos BoundingBoxes
    INPUT: dos BoundingBoxes colisonadas (box1 y box2) que representan las entidades a comprobar
    OUTPUT: Un Vector3 que indica la dirección de la colisión:
        - (1.0f, 0.0f, 0.0f)    -> Colisiona desde la derecha
        - (-1.0f, 0.0f, 0.0f)   -> Colisiona desde la izquierda
        - (0.0f, 0.0f, 1.0f)    -> Colisiona desde abajo
        - (0.0f, 0.0f, -1.0f)   -> Colisiona desde arriba
*/
Vector3 Physics::checkCollisionDirection(BoundingBOX& box1, BoundingBOX& box2) {
    // Calculamos las distancias desde las caras de box1 a box2
    float distLeft = std::abs(box1.max.x - box2.min.x);  // Cara izquierda de box2
    float distRight = std::abs(box1.min.x - box2.max.x); // Cara derecha de box2
    float distFront = std::abs(box1.min.z - box2.max.z); // Cara frontal de box2
    float distBack = std::abs(box1.max.z - box2.min.z);  // Cara trasera de box2

    // Encuentra la distancia mínima para determinar la dirección de colisión
    float minDist = std::min({distLeft, distRight, distFront, distBack});
    Vector3 direccion;

    // Colisión desde la izquierda
    if (minDist == distLeft) {
        direccion = Vector3{-1.0f, 0.0f, 0.0f};
        return  direccion;
    }
    // Colisión desde la derecha
    else if (minDist == distRight) {
        direccion=Vector3{1.0f, 0.0f, 0.0f};
        return direccion;
    }
    // Colisión desde delante
    else if (minDist == distFront) {
        direccion =Vector3{0.0f, 0.0f, 1.0f};
        return direccion;
    }
    // Colisión desde detrás
    else if (minDist == distBack) {
        direccion =Vector3{0.0f, 0.0f, -1.0f};
        return direccion;
    }

    return Vector3{0.0f, 0.0f, 0.0f}; // Si no hay colision
}



/*
    Detecta las colisiones con los limites del mapa y los bloques NO destruibles
    INPUT: EntityManager y Entity
    OUTPUT: ninguno
*/
void Physics::irrompibleCollision(EntityManager &em, Entity &e){
    auto &player = em.fisicas.get(e.fisica_key); // obtengo los componentes fisicos de la entidad (PLAYER)
    BoundingBOX boundingBox = player.boundingBox;
    std::vector<Vector3> posiciones = getPosicionesCubos(); //obtengo las posiciones de los bloques irrompibles


    bool colision = false;
    Vector3 dirColision{0.0f, 0.0f, 0.0f};

    for (const auto &pos : posiciones) {
        // Creo un boundingBox para el cubo límite
        BoundingBOX cubeBox = {
            (Vector3){pos.x - 1.0f, pos.y - 1.0f, pos.z - 1.0f},
            (Vector3){pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f}
        };

        // Verificamos si hay colisión
        if (checkBoxesCollision(boundingBox, cubeBox)) {
            colision = true;
            dirColision = checkCollisionDirection(boundingBox, cubeBox);
            break; // Salimos después de encontrar la primera colisión
        }
    }
    if (colision) {
        mapCollision(em, e, dirColision.x, dirColision.z);
    }
}


/*
    Método que detecta colisiones entre el jugador y los bloques destruibles
    INPUT: EntityManager y Entity
    OUTPUT: Ninguno
*/
void Physics::destruibleCollision(EntityManager &em, Entity &e){
    auto &player = em.fisicas.get(e.fisica_key);    // obtengo los componentes fisicos de la entidad (PLAYER)
    std::vector<Entity> vectorBloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);

    bool colision = false;
    Vector3 dirColision{0.0f, 0.0f, 0.0f};

    for(const Entity &entidad : vectorBloquesDestruibles){
        auto &physEntidad = em.fisicas.get(entidad.fisica_key);
        physEntidad.updateBoundingBox();
        if(checkBoxesCollision(player.boundingBox, physEntidad.boundingBox)){
            colision = true;
            dirColision = checkCollisionDirection(player.boundingBox, physEntidad.boundingBox);
            break;
        }
    }
    if (colision) {
        mapCollision(em, e, dirColision.x, dirColision.z);
    }
}





/*
    Método que hace la interacción entre bombas y bloques destruibles.
    Cuando una bomba está explotando y no ha propagado su explosoín aún,
    calcula qué bloques destruibles debe eliminar llamando a calcularExplosión.
    INPUT: EntityManager
    OUTPUT: nada
*/

void Physics::bombaBloqueRompible(EntityManager &em) {
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    std::vector<Entity> bloquesAEliminar;

    for (Entity &bomba : bombas) {
        auto &fisicaBomba = em.fisicas.get(bomba.fisica_key);
        auto &bombBomba = em.bombs.get(bomba.bomb_key);

        if (bombBomba.isExploding && !bombBomba.explosionPropagated) {
            bombBomba.explosionPropagated = true;

            std::vector<Entity> bloques = calcularExplosion(em, fisicaBomba, bombBomba);
            for (const auto &bloque : bloques) {
                bloquesAEliminar.push_back(bloque);
            }
        }
    }

    for(Entity &aux : bloquesAEliminar){
        em.eraseEntity(aux.id);
    }
}




/*
    METODO PROVISONAL
    Metodo que crea y devuelve las posiciones de los límites y de los cubos no destruibles
    INPUT: nada
    OUTPUT: el vector con las posiciones de los bloques NO rompibles
*/
std::vector<Vector3> Physics::getPosicionesCubos() {
    std::vector<Vector3> posiciones;

    // Parámetros de la cuadrícula
    float tileSize = 2.0f;

    // Lógica para los bloques de los bordes
    Vector3 aux{2.0f, 2.0f, 2.0f};
    Vector3 pos_derecha{26.0f, 0.0f, -4.0f};
    Vector3 pos_izquierda{-2.0f, 0.0f, -4.0f};
    Vector3 pos_arriba{0.0f, 0.0f, -2.0f};
    Vector3 pos_abajo{0.0f, 0.0f, 22.0f};

    std::vector<Vector3> position = {pos_derecha, pos_arriba, pos_izquierda, pos_abajo};

    int altura_size = 15;  // Número de bloques en altura (Z)
    int anchura_size = 13; // Número de bloques en anchura (X)
    int queFila = 0;

    // Añadir posiciones de los bloques de los bordes
    for (int i = 0; queFila < 4; i++) {
        for (int j = 0; j < altura_size; j++) {
            posiciones.push_back(position[queFila]);
            position[queFila].z += aux.z;
        }
        queFila++;
        for (int j = 0; j < anchura_size; j++) {
            posiciones.push_back(position[queFila]);
            position[queFila].x += aux.x;
        }
        queFila++;
    }

    // Lógica para los bloques no destruibles dentro del mapa
    int ancho = 6;  // Número de bloques no destruibles en X
    int alto = 5;   // Número de bloques no destruibles en Z
    Vector3 InicioBloquesNo{2.0f, 0.0f, 2.0f};

    for (int i = 0; i < alto; i++) {
        for (int j = 0; j < ancho; j++) {
            posiciones.push_back({InicioBloquesNo.x + (4.0f * j), InicioBloquesNo.y, InicioBloquesNo.z});
        }
        InicioBloquesNo.z += 4.0f;
    }

    return posiciones;
}



/*
    METODO PROVISONAL: no las debo generar aqui
    Método que genera y devuelve una lista de las coordenadas
    INPUT: nada
    OUTPUT: posiciones centrales de todas las celdas del grid.
*/
std::vector<Vector3> Physics::getGridCoordinates() {
    float tileSize = 2.0f;
    int gridWidth = 13;
    int gridHeight = 11;

    //origen de la cuadrícula
    float startX = -1.0f;
    float startZ = -1.0f;

    std::vector<Vector3> gridCoordinates;

    //generar las coordenadas centrales de cada celda
    for (int z = 0; z < gridHeight; z++) {
        for (int x = 0; x < gridWidth; x++) {
            float coordX = startX + (x * tileSize) + (tileSize * 0.5f); // Ajuste al centro
            float coordZ = startZ + (z * tileSize) + (tileSize * 0.5f); // Ajuste al centro
            gridCoordinates.push_back(Vector3{coordX, 0.0f, coordZ});
        }
    }

    return gridCoordinates;
}





/*
    Método que ajusta la posición del jugador al centro de la celda más cercana
    INPUT: EntityManager, Entity, dirColisionX, dirColisionZ
    OUTPUT: Ninguno
*/
void Physics::mapCollision(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ) {
    auto &fisicas = em.fisicas.get(player.fisica_key);
    std::vector<Vector3> gridCoordinates = getGridCoordinates();

    // Encontrar la celda más cercana
    Vector3 closestCell = gridCoordinates[0];
    float minDistance = std::numeric_limits<float>::max();  //valor máximo que puede almacenar un float (para que cualquier distnacia calculada sea menor)

    for (const auto &cell : gridCoordinates) {
        float distance =
            std::pow(fisicas.x - cell.x, 2) +
            std::pow(fisicas.z - cell.z, 2);

        if (distance < minDistance) {
            minDistance = distance;
            closestCell = cell;
        }
    }

    // Ajustar la posición del jugador al centro dependiendo si choca por izq/drch o arriba/abajo
    //izq/drch
    if (dirColisionX != 0.0f) {
        fisicas.x = closestCell.x;
    }
    //arriba/abajo
    if (dirColisionZ != 0.0f) {
        fisicas.z = closestCell.z;
    }
}


/*
    Método que calcula qué bloques destructibles son alcanzados por la explosión
    Cuando encuentra un bloque destruible para el rango de la explosión en esa direccion.
    También hace que si una explosión toca una bomba, esta explote
    EN GENERAL SE OCUPA DE CUALQUIER COSA QUE PASA CON LAS EXPLOSIONES
    INPUT: EntityManager y fisicaComponent
    OUTPUT: std::vector<Entity> con los bloques destruibles a eliminar
*/
std::vector<Entity> Physics::calcularExplosion(EntityManager &em, fisicaComponent &bomba, bombaComponent &bombaPOS) {
    std::vector<Entity> bloquesAEliminar;
    std::vector<Entity> bloquesDestruibles = em.getEntitiesByType(EntityType::DESTRUIBLE);
    std::vector<Vector3> posicionesIrrompibles = getPosicionesCubos();
    std::vector<Entity> bombas = em.getEntitiesByType(EntityType::BOMBA);
    std::vector<Entity> NPCs = em.getEntitiesByType(EntityType::NPC);

    float tileSize = 2.0f;
    int range = bombaPOS.expRange;

    // Definir direcciones de propagación
    std::vector<std::pair<int, int>> direcciones = {
        {1, 0},   // Derecha
        {-1, 0},  // Izquierda
        {0, 1},   // Abajo
        {0, -1}   // Arriba
    };

    for (std::pair<int, int> dir : direcciones) {
        int dx = dir.first;
        int dz = dir.second;

        for (int step = 1; step <= range; step++) {
            int checkX = (int)round(bomba.x / tileSize) + dx * step;
            int checkZ = (int)round(bomba.z / tileSize) + dz * step;

            bool bloqueEncontrado = false;

            // Verificar bloques irrompibles
            for (const Vector3 &pos : posicionesIrrompibles) {
                int irrompibleTileX = (int)(round(pos.x / tileSize));
                int irrompibleTileZ = (int)(round(pos.z / tileSize));

                if (checkX == irrompibleTileX && checkZ == irrompibleTileZ) {
                    bloqueEncontrado = true;
                    break;
                }
            }
            if (bloqueEncontrado) {
                break;
            }

            // Verificar bloques destruibles
            for (Entity &destruible : bloquesDestruibles) {
                auto &physBloque = em.fisicas.get(destruible.fisica_key);

                int destruibleTileX = (int)(round(physBloque.x / tileSize));
                int destruibleTileZ = (int)(round(physBloque.z / tileSize));

                if (checkX == destruibleTileX && checkZ == destruibleTileZ) {
                    bloquesAEliminar.push_back(destruible);
                    bloqueEncontrado = true;
                    break;
                }
            }
            if (bloqueEncontrado) {
                break;
            }

            // Verificar otras bombas
            for (Entity &bombaEntidad : bombas) {
                auto &physBomba = em.fisicas.get(bombaEntidad.fisica_key);
                auto &bombBomba = em.bombs.get(bombaEntidad.bomb_key);

                int bombaTileX = (int)(round(physBomba.x / tileSize));
                int bombaTileZ = (int)(round(physBomba.z / tileSize));

                if (checkX == bombaTileX && checkZ == bombaTileZ) {
                    // Marcar bomba para explotar pero detener la propagación
                    if (!bombBomba.isExploding) {
                        bombBomba.isExploding = true;
                        bombBomba.lifetime = bombBomba.explosionDuration;
                    }
                    bloqueEncontrado = true;
                    break;
                }
            }
            if (bloqueEncontrado) {
                break;
            }

            // Verificar otras entidades como el player o NPCs (si corresponde)
            for (Entity &entidad : em.getEntities()) {
                if (entidad.type == EntityType::PLAYER || entidad.type == EntityType::NPC) {
                    auto &physEntidad = em.fisicas.get(entidad.fisica_key);

                    int entidadTileX = (int)(round(physEntidad.x / tileSize));
                    int entidadTileZ = (int)(round(physEntidad.z / tileSize));

                    if (checkX == entidadTileX && checkZ == entidadTileZ) {
                        physEntidad.vida = 0.0f;
                        bloqueEncontrado = true;
                        break;
                    }
                }
            }
            if (bloqueEncontrado) {
                break;
            }
        }
    }

    return bloquesAEliminar;
}