/*
    Estructura de todos los nodos que se utilizan en el utility (basados en el bt)
    Para meter el valor a danerLevel, distanceToBomb y todo eso hay que hacer otros metodos. Seguramente en IaSystem
*/

#ifndef UTILITY_SYSTEM_H
#define UTILITY_SYSTEM_H

#include <vector>
#include <memory>
#include <limits>
#include "astar.h"
class EntityManager;
class Entity;
class IASystem;
class BombSystem;
class MapSystem;

// Clase base para los nodos del sistema de utilidad
class Action {
public:
    virtual ~Action() = default;

    // Método para calcular la utilidad del nodo
    virtual float calculateUtility() const = 0;

    // Método para ejecutar la acción del nodo
    virtual void run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem) const = 0;
};

// Funciones adicionales
bool crearCamino(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem);

// Clase para gestionar la evaluación de nodos basados en utilidad
class UtilitySelector {
private:
    std::vector<std::shared_ptr<Action>> childs;

public:
    // Agregar una acción al selector
    void addAction(std::shared_ptr<Action> action) {
        childs.push_back(action);
    }

    // Evaluar y ejecutar la acción con la utilidad más alta
    void evaluateAndExecute(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem);
};

// Nodo: Crear Camino de Huida
class CrearCaminoHuida : public Action {
private:
    const float& dangerLevel;
    const float& distanceToBomb;
    const bool& hasPath;
    const bool& hasHuidaPath;
   
public:
    // Constructor por defecto
    CrearCaminoHuida(const float& dangerLevel, const float& distanceToBomb, const bool& hasPath, const bool& hasHuidaPath)
        : dangerLevel(dangerLevel), distanceToBomb(distanceToBomb), hasPath(hasPath) , hasHuidaPath(hasHuidaPath){}

    // Ejecuta la formula
    float calculateUtility() const override;
    void run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem) const override;
};

// Nodo: Crear Camino de Ida
class CrearCaminoIda : public Action {
private:
    const float& dangerLevel;
    const float& distanceToTarget;
    const bool& hasPath;

public:
    CrearCaminoIda(const float& dangerLevel, const float& distanceToTarget, const bool& hasPath)
        : dangerLevel(dangerLevel), distanceToTarget(distanceToTarget), hasPath(hasPath) {}

    float calculateUtility() const override;
    void run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem) const override;
};

// Nodo: Wait
class Wait : public Action {
public:
    enum Mode {LEFT, RIGHT};
private:
    Mode mode;
    const bool& hasPath;
    const float& dangerLevel;
    const bool& canEscapeAfterBomb;

public:
    Wait(Mode mode, const bool& hasPath, const float& dangerLevel, const bool& canEscapeAfterBomb)
        : mode(mode), hasPath(hasPath), dangerLevel(dangerLevel), canEscapeAfterBomb(canEscapeAfterBomb) {}

    float calculateUtility() const override;
    void run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem) const override;
};

// Nodo: Mover NPC
class MoverNPC : public Action {
private:
    const bool& hasPath;
    const float& distanceTraveled;
    const float& totalPathDistance;
    const bool& inPositionToPlaceBomb;

public:
    MoverNPC(const bool& hasPath, const float& distanceTraveled, const float& totalPathDistance, const bool& inPositionToPlaceBomb)
        : hasPath(hasPath), distanceTraveled(distanceTraveled), totalPathDistance(totalPathDistance), inPositionToPlaceBomb(inPositionToPlaceBomb) {}

    float calculateUtility() const override;
    void run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem) const override;
};

// Nodo: Colocar Bomba
class ColocarBomba : public Action {
private:
    const bool& inPositionToPlaceBomb;
    const bool& canEscapeAfterBomb;

public:
    ColocarBomba(const bool& inPositionToPlaceBomb, const bool& canEscapeAfterBomb)
        : inPositionToPlaceBomb(inPositionToPlaceBomb), canEscapeAfterBomb(canEscapeAfterBomb) {}

    float calculateUtility() const override;
    void run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& BombSystem, MapSystem& mapsystem) const override;
};




/*
    NODO ROOT QUE EJECUTA LOS HIJOS
*/
class SequenceNode {
private:
    std::vector<std::shared_ptr<UtilitySelector>> children;

public:
    // Agregar un nodo hijo al sequence
    void addChild(std::shared_ptr<UtilitySelector> child) {
        children.push_back(child);
    }

    // Evaluar y ejecutar los nodos en orden
    void evaluateAndExecute(std::vector<std::vector<int>> mapa, EntityManager& em, Entity& e, IASystem& iaSystem, BombSystem& bombsystem, MapSystem& mapsystem) {
        for (const auto& child : children) {
            child->evaluateAndExecute(mapa, em, e, iaSystem, bombsystem, mapsystem);
        }
    }
};

#endif // UTILITY_SYSTEM_H
