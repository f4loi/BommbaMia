#include "bt.h"

// Implementación de Sequence
bool Sequence::run() {
    std::cout << "EJECUTO NODO SECUENCIA\n";
    for (const auto& child : children) {
        if (!child->run()) {
            return false; // Fracaso si uno de los hijos falla
        }
    }
    return true; // Éxito si todos los hijos tienen éxito
}

// Implementación de Selector
bool Selector::run() {
    std::cout << "EJECUTO NODO SELECTOR\n";
    for (const auto& child : children) {
        if (child->run()) {
            return true; // Éxito si uno de los hijos tiene éxito
        }
    }
    return false; // Fracaso si ninguno tiene éxito
}

// Implementación de Condition
Condition::Condition(const std::string& desc) : description(desc) {}

bool Condition::run() {
    std::cout << "CONDICION: " << description << "\n";
    bool result = false; // Resultado ficticio
    std::cout << "Resultado de la condición: " << (result ? "Sí" : "No") << "\n";
    return result;
}

// Implementación de Act
Act::Act(ActionType type) : actionType(type) {}

bool Act::run() {
    // Manejo de acciones con un switch
    switch (actionType) {
        case ActionType::PonerseACubierto:
            std::cout << "ACCIÓN: Ponerse a cubierto\n";
            return true;
        case ActionType::IrAlDestino:
            std::cout << "ACCIÓN: Ir al destino\n";
            return true;
        case ActionType::PonerBomba:
            std::cout << "ACCIÓN: Poner bomba\n";
            return true;
        default:
            std::cout << "ACCIÓN: Desconocida\n";
            return false;
    }
}
