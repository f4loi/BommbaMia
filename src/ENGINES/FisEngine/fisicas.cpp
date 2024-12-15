#include "fisicas.h"

/*
    Physics::update
    ----------------
    Actualiza la física del jugador, incluyendo su BoundingBox, y verifica colisiones con límites.
    INPUT:
        - EntityManager& em: Referencia al gestor de entidades.
    OUTPUT: Ninguno.
*/
void Physics::update(EntityManager &em) {
    Entity &player = em.getEntityOfType(EntityType::PLAYER); // Obtiene la entidad del jugador
    auto &fisicas = em.fisicas.get(player.fisica_key);       // Obtiene el componente físico del jugador

    fisicas.updateBoundingBox(); // Actualiza el BoundingBox del jugador
    limitCollision(em, player);  // Verifica colisiones con los límites del mapa
}

/*
    Physics::getPosicionesCubos
    ----------------------------
    Genera las posiciones de los límites del mapa y los bloques no destruibles.
    INPUT: Ninguno.
    OUTPUT:
        - std::vector<Vector3>: Vector con las posiciones de los cubos del mapa.
*/
std::vector<Vector3> Physics::getPosicionesCubos() {
    std::vector<Vector3> posiciones;

    // Tamaño de cada tile y dimensiones de la cuadrícula
    float tileSize = 2.0f;
    int gridWidth = 13;    // Ancho de la cuadrícula
    int gridHeight = 11;   // Alto de la cuadrícula

    Vector3 aux{2.0f, 2.0f, 2.0f};
    Vector3 pos_derecha{14.0f, 0.0f, -14.0f};
    Vector3 pos_izquierda{-14.0f, 0.0f, -14.0f};
    Vector3 pos_arriba{-12.0f, 0.0f, -12.0f};
    Vector3 pos_abajo{-12.0f, 0.0f, 12.0f};

    std::vector<Vector3> position = {pos_derecha, pos_arriba, pos_izquierda, pos_abajo};

    int altura_size = 15;   // Altura de los bloques
    int anchura_size = 13;  // Anchura de los bloques
    int queFila = 0;

    // Genera posiciones de los límites del mapa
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

    // Genera posiciones de bloques no destruibles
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
    Physics::checkBoxesCollision
    -----------------------------
    Comprueba si hay colisión entre dos BoundingBoxes.
    INPUT:
        - BoundingBOX& box1: Primer BoundingBox.
        - BoundingBOX& box2: Segundo BoundingBox.
    OUTPUT:
        - bool: True si colisionan, False en caso contrario.
*/
bool Physics::checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2) {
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
    Physics::checkCollisionDirection
    ---------------------------------
    Determina la dirección de una colisión entre dos BoundingBoxes.
    INPUT:
        - BoundingBOX& box1: Primer BoundingBox.
        - BoundingBOX& box2: Segundo BoundingBox.
    OUTPUT:
        - Vector3: Dirección de la colisión.
*/
Vector3 Physics::checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2) {
    float distLeft = std::abs(box1.max.x - box2.min.x);
    float distRight = std::abs(box1.min.x - box2.max.x);
    float distFront = std::abs(box1.min.z - box2.max.z);
    float distBack = std::abs(box1.max.z - box2.min.z);

    float minDist = std::min({distLeft, distRight, distFront, distBack});

    if (minDist == distLeft) {
        return Vector3{-1.0f, 0.0f, 0.0f}; // Colisión desde la izquierda
    } else if (minDist == distRight) {
        return Vector3{1.0f, 0.0f, 0.0f};  // Colisión desde la derecha
    } else if (minDist == distFront) {
        return Vector3{0.0f, 0.0f, 1.0f};  // Colisión desde delante
    } else if (minDist == distBack) {
        return Vector3{0.0f, 0.0f, -1.0f}; // Colisión desde detrás
    }
    return Vector3{0.0f, 0.0f, 0.0f};      // No hay colisión
}

/*
    Physics::limitCollision
    -------------------------
    Detecta y maneja colisiones entre el jugador y los límites del mapa o bloques no destruibles.
    INPUT:
        - EntityManager& em: Referencia al gestor de entidades.
        - Entity& e: Referencia a la entidad a comprobar.
    OUTPUT: Ninguno.
*/
void Physics::limitCollision(EntityManager &em, Entity &e) {
    auto &player = em.fisicas.get(e.fisica_key);
    BoundingBOX boundingBox = player.boundingBox;
    std::vector<Vector3> posiciones = getPosicionesCubos();

    bool colision = false;
    Vector3 dirColision{0.0f, 0.0f, 0.0f};

    for (const auto &pos : posiciones) {
        BoundingBOX cubeBox = {
            {pos.x - 1.0f, pos.y - 1.0f, pos.z - 1.0f}, // Límite inferior del cubo
            {pos.x + 1.0f, pos.y + 1.0f, pos.z + 1.0f}  // Límite superior del cubo
        };

        if (checkBoxesCollision(boundingBox, cubeBox)) {
            colision = true;
            dirColision = checkCollisionDirection(boundingBox, cubeBox);
            break; // Detenemos al encontrar la primera colisión
        }
    }
    if (colision) {
        manageCollision(em, e, dirColision.x, dirColision.z);
    }
}

/*
    Physics::manageCollision
    --------------------------
    Maneja las colisiones del jugador ajustando su posición para evitar que atraviese obstáculos.
    INPUT:
        - EntityManager& em: Referencia al gestor de entidades.
        - Entity& e: Entidad que ha colisionado.
        - float dirColisionX: Dirección de la colisión en el eje X.
        - float dirColisionZ: Dirección de la colisión en el eje Z.
    OUTPUT: Ninguno.
*/
void Physics::manageCollision(EntityManager &em, Entity &e, float dirColisionX, float dirColisionZ) {
    auto &player = em.fisicas.get(e.fisica_key);

    // Ajuste en el eje X
    if (dirColisionX != 0.0f) {
        if (dirColisionX > 0) {
            player.x = player.boundingBox.max.x; // Colisión por la derecha
        } else {
            player.x = player.boundingBox.min.x; // Colisión por la izquierda
        }
        player.vx = 0.0f; // Detiene el movimiento en X
    }

    // Ajuste en el eje Z
    if (dirColisionZ != 0.0f) {
        if (dirColisionZ > 0) {
            player.z = player.boundingBox.max.z; // Colisión por abajo
        } else {
            player.z = player.boundingBox.min.z; // Colisión por arriba
        }
        player.vz = 0.0f; // Detiene el movimiento en Z
    }
}
