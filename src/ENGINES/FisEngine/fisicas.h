#ifndef PHYSICSENGINE_H
#define PHYSICSENGINE_H

#include "../ECS/EntityManager.h"  // Gestión de entidades
#include "../ECS/entity.h"         // Definición de las entidades
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

/*
 * Estructura: Physics
 * ---------------------
 * Implementa la lógica física del juego, incluyendo detección de colisiones,
 * manejo de límites del mapa y actualización de las entidades físicas.
 */
struct Physics {

    /*
     * Método: update
     * ----------------
     * Actualiza los componentes físicos de las entidades, recalculando las colisiones
     * y ajustando las posiciones si es necesario.
     * INPUT:
     *   - EntityManager &em: Referencia al gestor de entidades.
     * OUTPUT: Ninguno.
     */
    void update(EntityManager &em);

    /*
     * Método: getPosicionesCubos
     * ---------------------------
     * Calcula las posiciones de los bloques del mapa, tanto los límites como los
     * bloques no destruibles, para su uso en detección de colisiones.
     * INPUT: Ninguno.
     * OUTPUT:
     *   - std::vector<Vector3>: Vector que contiene las posiciones de los cubos.
     */
    std::vector<Vector3> getPosicionesCubos();

    /*
     * Método: checkBoxesCollision
     * ----------------------------
     * Comprueba si dos `BoundingBOX` colisionan entre sí.
     * INPUT:
     *   - BoundingBOX &box1: Primer BoundingBox.
     *   - BoundingBOX &box2: Segundo BoundingBox.
     * OUTPUT:
     *   - bool: True si hay colisión, False si no hay.
     */
    bool checkBoxesCollision(BoundingBOX &box1, BoundingBOX &box2);

    /*
     * Método: checkCollisionDirection
     * --------------------------------
     * Calcula la dirección de una colisión entre dos `BoundingBOX`.
     * INPUT:
     *   - BoundingBOX &box1: Primer BoundingBox.
     *   - BoundingBOX &box2: Segundo BoundingBox.
     * OUTPUT:
     *   - Vector3: Dirección de la colisión.
     *     - (-1.0f, 0.0f, 0.0f): Colisión desde la izquierda.
     *     - (1.0f, 0.0f, 0.0f): Colisión desde la derecha.
     *     - (0.0f, 0.0f, -1.0f): Colisión desde arriba.
     *     - (0.0f, 0.0f, 1.0f): Colisión desde abajo.
     */
    Vector3 checkCollisionDirection(BoundingBOX &box1, BoundingBOX &box2);

    /*
     * Método: limitCollision
     * -----------------------
     * Detecta colisiones entre una entidad y los límites del mapa o bloques no destruibles.
     * Ajusta la posición de la entidad si hay colisión.
     * INPUT:
     *   - EntityManager &em: Referencia al gestor de entidades.
     *   - Entity &e: Referencia a la entidad que se verifica.
     * OUTPUT: Ninguno.
     */
    void limitCollision(EntityManager &em, Entity &e);

    /*
     * Método: manageCollision
     * ------------------------
     * Ajusta la posición de una entidad para evitar que atraviese objetos
     * después de detectar una colisión.
     * INPUT:
     *   - EntityManager &em: Referencia al gestor de entidades.
     *   - Entity &e: Referencia a la entidad que colisionó.
     *   - float colisionX: Dirección de la colisión en el eje X.
     *   - float colisionZ: Dirección de la colisión en el eje Z.
     * OUTPUT: Ninguno.
     */
    void manageCollision(EntityManager &em, Entity &e, float colisionX, float colisionZ);

};

#endif  // PHYSICSENGINE_H
