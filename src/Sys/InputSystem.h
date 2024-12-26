#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include <unordered_map>
#include <string>

class InputSystem {
public:
    // Constructor y destructor
    InputSystem();
    ~InputSystem();

    // Actualiza el mapa de inputs
    void actualizarInputMap();

    // Obtiene una referencia constante al mapa de inputs
    const std::unordered_map<std::string, bool>& getInputMap() const;

private:
    // Mapa de booleanos para las entradas
    std::unordered_map<std::string, bool> inputMap;
};

#endif // INPUTSYSTEM_H
