#ifndef BT_H
#define BT_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>

// Clase base Node
struct Node {
    std::vector<std::shared_ptr<Node>> children;

    virtual bool run() = 0; // Método virtual puro
    virtual ~Node() = default; // Destructor virtual
};

// Nodo específico: Sequence
struct Sequence : Node {
    bool run() override;
};

// Nodo específico: Selector
struct Selector : Node {
    bool run() override;
};

// Nodo específico: Condition
struct Condition : Node {
    std::string description;

    explicit Condition(const std::string& desc);
    bool run() override;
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
    bool run() override;
};

#endif // BT_H
