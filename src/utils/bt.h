#ifndef BT_H
#define BT_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
class Entity;
class EntityManager;

// Clase base Node
struct Node {
    std::vector<std::shared_ptr<Node>> children;

    virtual bool run(std::vector<std::vector<int>>, EntityManager&, Entity) = 0; // Método virtual puro
    virtual ~Node() = default; // Destructor virtual
};

// Nodo específico: Sequence
struct Sequence : Node {
    bool run(std::vector<std::vector<int>>, EntityManager&, Entity) override;
};

// Nodo específico: Selector
struct Selector : Node {
    bool run(std::vector<std::vector<int>>, EntityManager&, Entity) override;
};

enum class ConditionType {
    EstoyASalvo
};

// Nodo específico: Condition
struct Condition : Node {
    ConditionType conditionType;

    explicit Condition(ConditionType type);
    bool run(std::vector<std::vector<int>>, EntityManager&, Entity) override;
};

// Enumerador para los tipos de acción
enum class ActionType {
    PonerseACubierto,
    IrAlDestino,
    PonerBomba
};

// Nodo específico: Act
struct Act : Node {
    ActionType actionType;

    explicit Act(ActionType type);
    bool run(std::vector<std::vector<int>>, EntityManager&, Entity) override;
};

#endif // BT_H
