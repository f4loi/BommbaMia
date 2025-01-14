#ifndef BT_H
#define BT_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include "graph.h"

class EntityManager;  
class Entity;         
class IASystem;  
class MapSystem;
class BombSystem;
class Enemy;


struct bt{
    void limpiarNpcPath();
};
// Clase base Node
struct Node {
    std::vector<std::shared_ptr<Node>> children;

    virtual bool run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) = 0; // Método virtual puro
    virtual ~Node() = default; // Destructor virtual
};

// Nodo específico: Sequence
struct Sequence : Node {
    bool run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) override;
};

// Nodo específico: Selector
struct Selector : Node {
    bool run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) override;
};

enum class ConditionType {
    EstoyASalvo
};

// Nodo específico: Condition
struct Condition : Node {
    ConditionType conditionType;

    explicit Condition(ConditionType type);
    bool run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) override;
};

// Enumerador para los tipos de acción
enum class ActionType {
    PonerseACubierto,
    IrAlDestino,
    PonerBomba,
    CrearCamino
};

// Nodo específico: Act
struct Act : Node {
    ActionType actionType;
    bool bombaplaced = false;
    int espera = 1000;

    explicit Act(ActionType type);
    bool run(std::vector<std::vector<int>> mapa, EntityManager& em, Entity e, IASystem& iaSystem, MapSystem& mapsystem, BombSystem& bombsystem) override;
};





#endif // BT_H
