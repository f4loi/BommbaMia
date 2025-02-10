#include "InputSystem.h"
#include "raylib.h"

InputSystem::InputSystem(EventSystem* eventSystem)
    : eventSystem(eventSystem)
{
}

InputSystem::~InputSystem() {
}

void InputSystem::actualizarInputMap(Entity& player) {
    inputMap["moveRight"] = IsKeyDown(KEY_D);
    inputMap["moveLeft"] = IsKeyDown(KEY_A);
    inputMap["moveUp"] = IsKeyDown(KEY_W);
    inputMap["moveDown"] = IsKeyDown(KEY_S);
    inputMap["placeBomb"] = IsKeyPressed(KEY_SPACE);
    inputMap["enter"] = IsKeyPressed(KEY_ENTER);
    inputMap["pause"] = IsKeyPressed(KEY_P);

    // Si el EventSystem está disponible, disparamos los eventos de forma instantánea
    if (eventSystem) {
        if (inputMap["moveRight"]) eventSystem->triggerEvent(EventType::MOVE_RIGHT, player);
        if (inputMap["moveLeft"]) eventSystem->triggerEvent(EventType::MOVE_LEFT, player);
        if (inputMap["moveUp"]) eventSystem->triggerEvent(EventType::MOVE_UP, player);
        if (inputMap["moveDown"]) eventSystem->triggerEvent(EventType::MOVE_DOWN, player);
        if (inputMap["placeBomb"]) eventSystem->triggerEvent(EventType::PLACE_BOMB, player);
        if (inputMap["pause"]) eventSystem->triggerEvent(EventType::PAUSE, player);
        if (inputMap["enter"]) eventSystem->triggerEvent(EventType::ENTER, player);
    }
}

const std::unordered_map<std::string, bool>& InputSystem::getInputMap() const {
    return inputMap;
}
