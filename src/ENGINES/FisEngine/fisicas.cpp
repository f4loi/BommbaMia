#include "fisicas.h"



void Physics::update(EntityManager &em){
    Entity& player = em.getEntityOfType(EntityType::PLAYER);

    auto &fisicas = em.fisicas.get(player.fisica_key); // obtengo los componentes fisicos de la entidad (PLAYER)
    fisicas.updateBoundingBox();

    irrompibleCollision(em, player);
    destruibleCollision(em, player);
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
    No deja avanzar a la entidad que se le pase por parematro en la dirección que haya chocado
    INPUT: EntityManager y Entity y la dirección de la colisión tnato en x como en z
    OUTPUT: nada
*/
void Physics::manageCollision(EntityManager &em, Entity &e, float dirColisionX, float dirColisionZ) {
    auto &player = em.fisicas.get(e.fisica_key);    // obtengo los componentes fisicos de la entidad (PLAYER)

    // Ajustar la posición del jugador según la dirección de la colisión:
    // Si hay colisión en el eje X
    if (dirColisionX != 0.0f) {
        if (dirColisionX > 0) {
            player.x = player.boundingBox.max.x; // Colisión por la derecha
        } else {
            player.x = player.boundingBox.min.x; // Colisión por la izquierda
        }
        player.vx = 0.0f;
    }

    // Si hay colisión en el eje Z
    if (dirColisionZ != 0.0f) {
        if (dirColisionZ > 0) {
            player.z = player.boundingBox.max.z; // Colisión por abajo
        } else {
            player.z = player.boundingBox.min.z; // Colisión por arriba
        }
        player.vz = 0.0f;
    }
}





/*
    Detecta las colisiones con los limites del mapa y los bloques NO destruibles
    INPUT: EntityManager y Entity
    OUTPUT: ninguno
*/
void Physics::irrompibleCollision(EntityManager &em, Entity &e){
    auto &player = em.fisicas.get(e.fisica_key); // obtengo los componentes fisicos de la entidad (PLAYER)
    BoundingBOX boundingBox = player.boundingBox;
    std::vector<Vector3> posiciones = getPosicionesCubos();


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
        manageCollision(em, e, dirColision.x, dirColision.z);
        snapToClosestCell(em, e, dirColision.x, dirColision.z);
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
        if(checkBoxesCollision(player.boundingBox, physEntidad.boundingBox)){
            std::cout << "colisiona" << std::endl;
            colision = true;
            dirColision = checkCollisionDirection(player.boundingBox, physEntidad.boundingBox);
            break;
        }
    }
    if (colision) {
        manageCollision(em, e, dirColision.x, dirColision.z);
    }
}




/*
    METODO PROVISONAL
    Metodo que crea y devuelve las posiciones de los límites y de los cubos no destruibles
    INPUT: las dos BoudningBOX que queremos ver si colisionan
    OUTPUT: true -> colisionan
            false-> NO colisionan
*/
std::vector<Vector3> Physics::getPosicionesCubos() {
    std::vector<Vector3> posiciones;

    // Parámetros de la cuadrícula
    float tileSize = 2.0f;
    int gridWidth = 13;    // Número de tiles en la anchura
    int gridHeight = 11;   // Número de tiles en la altura

    // Lógica para el primer método: dibujaMapa
    Vector3 aux{2.0f, 2.0f, 2.0f};

    Vector3 pos_derecha{14.0f, 0.0f, -14.0f};
    Vector3 pos_izquierda{-14.0f, 0.0f, -14.0f};
    Vector3 pos_arriba{-12.0f, 0.0f, -12.0f};
    Vector3 pos_abajo{-12.0f, 0.0f, 12.0f};

    std::vector<Vector3> position = {pos_derecha, pos_arriba, pos_izquierda, pos_abajo};

    int altura_size = 15; // Altura de los bloques
    int anchura_size = 13; // Anchura de los bloques
    int queFila = 0;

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

    // Para los bloques NO desturibles
    int ancho = 6;
    int alto = 5;
    Vector3 InicioBloquesNo{-10.0f, 0.0f, -8.0f};

    for (int i = 0; i < alto; i++) {
        for (int j = 0; j < ancho; j++) {
            posiciones.push_back({InicioBloquesNo.x + (4.0f * j), InicioBloquesNo.y, InicioBloquesNo.z});
        }
        InicioBloquesNo.z += 4.0f;
    }

    return posiciones;
}



/*
    METODO PROVISONAL -> ESTE MÉTODO DEBERÍA ESTAR EN ENTITYMANAGER.CPP
    (Mejor dicho uno que sea getEntitysByType, porque ahora mismo existe ese método pero solo te devuleve el primero que encuentra)
    Descripción: Metodo devuelve un vector con los bloques destruibles.
    INPUT: EntityManager
    OUTPUT: El vector con los bloques destruibles
*/
std::vector<Entity> Physics::getBloquesDestruibles(EntityManager &em){
    std::vector<Entity> vectorEntities;
    vectorEntities=em.getEntities();

    std::vector<Entity> vectorBloquesDestruibles;

    for(const Entity& entidad : vectorEntities){
        if(entidad.type == EntityType::DESTRUIBLE){
            vectorBloquesDestruibles.push_back(entidad);
        }
    }

    return vectorBloquesDestruibles;
}



/*
    METODO PROVISONAL: no las debo generar aqui
    Método que genera y devuelve una lista de las coordenadas
    INPUT: nada
    OUTPUT: posiciones centrales de todas las celdas del grid.
*/
std::vector<Vector3> Physics::getGridCoordinates() {
    // Define los parámetros del grid
    float tileSize = 2.0f; // Tamaño de cada celda
    int gridWidth = 13;    // Número de celdas en el eje X
    int gridHeight = 11;   // Número de celdas en el eje Z

    float halfWidth = gridWidth * tileSize * 0.5f;
    float halfHeight = gridHeight * tileSize * 0.5f;

    std::vector<Vector3> gridCoordinates;

    // Generar las coordenadas centrales de cada celda
    for (int z = 0; z < gridHeight; z++) {
        for (int x = 0; x < gridWidth; x++) {
            float coordX = -halfWidth + (x * tileSize) + (tileSize * 0.5f);
            float coordZ = -halfHeight + (z * tileSize) + (tileSize * 0.5f);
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
void Physics::snapToClosestCell(EntityManager &em, Entity &player, float dirColisionX, float dirColisionZ) {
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

    // Ajustar la posición del jugador al centro de la celda más cercana
    if (dirColisionX != 0.0f) {
        fisicas.x = closestCell.x;
    }
    if (dirColisionZ != 0.0f) {
        fisicas.z = closestCell.z;
    }
}
