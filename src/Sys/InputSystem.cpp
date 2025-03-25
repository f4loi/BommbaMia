#include "InputSystem.h"
#include "../utils/Const.h"

InputSystem::InputSystem(EventSystem* eventSystem)
    : eventSystem(eventSystem)
{
}

InputSystem::~InputSystem() {
}

void InputSystem::actualizarInputMap(Entity& player) {
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
    GLFWwindow* window = motorRaylib.getMotorDeJuego().getWindow();
    // Movimiento continuo
    inputMap["moveRight"] = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS; 
    inputMap["moveLeft"]  = glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS;
    inputMap["moveUp"]    = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
    inputMap["moveDown"]  = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;

    // --- DETECCIÓN ÚNICA PARA ENTER ---
    if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS) {
        if (!teclaEnter_presionada) {  // Si no estaba presionada antes
            teclaEnter_presionada = true;  
            inputMap["enter"] = true;  // Activar solo una vez
        } else {
            inputMap["enter"] = false;  // Evitar múltiples activaciones
        }
    } else { 
        teclaEnter_presionada = false;  // Reset cuando se suelte
    }

    // --- DETECCIÓN ÚNICA PARA ESPACIO ---
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        if (!teclaEspacio_presionada) {  
            teclaEspacio_presionada = true;
            inputMap["placeBomb"] = true;
        } else {
            inputMap["placeBomb"] = false;
        }
    } else { 
        teclaEspacio_presionada = false;
    }

    // --- DETECCIÓN ÚNICA PARA PAUSE (P) ---
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
        if (!teclaPause_presionada) {  
            teclaPause_presionada = true;
            inputMap["pause"] = !inputMap["pause"];  // Alternar
        }
    } else { 
        teclaPause_presionada = false;
    }

    // Enviar eventos si `eventSystem` está disponible
    if (eventSystem) {
        if (inputMap["moveRight"]) eventSystem->triggerEvent(EventType::MOVE_RIGHT, player);
        if (inputMap["moveLeft"])  eventSystem->triggerEvent(EventType::MOVE_LEFT, player);
        if (inputMap["moveUp"])    eventSystem->triggerEvent(EventType::MOVE_UP, player);
        if (inputMap["moveDown"])  eventSystem->triggerEvent(EventType::MOVE_DOWN, player);
        
        if (inputMap["placeBomb"]) {
            eventSystem->triggerEvent(EventType::PLACE_BOMB, player);
        }
        
        if (inputMap["enter"]) {
            eventSystem->triggerEvent(EventType::ENTER, player);
        }
        
        if (inputMap["pause"]) {
            eventSystem->triggerEvent(EventType::PAUSE, player);
        }
    }
}

const std::unordered_map<std::string, bool>& InputSystem::getInputMap() const {
    return inputMap;
}

