#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "EventSystem.h"
#include <unordered_map>
#include <string>

class InputSystem {
public:
    // Se inyecta el EventSystem para que se pueda usar al detectar inputs
    InputSystem(EventSystem* eventSystem = nullptr);
    ~InputSystem();

    // Actualiza el mapa de inputs y dispara eventos asociados
    void actualizarInputMap(Entity& player);

    const std::unordered_map<std::string, bool>& getInputMap() const;

private:
    std::unordered_map<std::string, bool> inputMap;
    EventSystem* eventSystem;  // Puntero al sistema de eventos central
};

#endif // INPUTSYSTEM_H
