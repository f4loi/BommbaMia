#include "InputSystem.h"

InputSystem::InputSystem() {
    // Inicializa el mapa de inputs si es necesario
}

InputSystem::~InputSystem() {
    // Limpieza si fuera necesaria
}

void InputSystem::actualizarInputMap() {
    inputMap["moveRight"] = IsKeyDown(KEY_D);
    inputMap["moveLeft"] = IsKeyDown(KEY_A);
    inputMap["moveUp"] = IsKeyDown(KEY_W);
    inputMap["moveDown"] = IsKeyDown(KEY_S);
    inputMap["placeBomb"] = IsKeyPressed(KEY_SPACE);
    inputMap["pause"] = IsKeyPressed(KEY_P);
    inputMap["prueba"] = IsKeyPressed(KEY_T);
}

const std::unordered_map<std::string, bool>& InputSystem::getInputMap() const {
    return inputMap;
}