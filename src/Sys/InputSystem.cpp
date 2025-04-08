#include "InputSystem.h"
#include "../utils/Const.h"

InputSystem::InputSystem(EventSystem* eventSystem)
    : eventSystem(eventSystem)
    // Inicialización de flags para teclado
    , teclaEnter_presionada(false)
    , teclaEspacio_presionada(false)
    , teclaPause_presionada(false)
    // Inicialización de flags para gamepad/joystick
    , botonA_presionado(false)
    , botonB_presionado(false)
    , botonStart_presionado(false)
{
}

InputSystem::~InputSystem() {
}

void InputSystem::actualizarInputMap(Entity& player) {
    // Se obtiene el motor para acceder a la ventana (necesaria para el teclado)
    ElMotorRaylib &motorRaylib = ElMotorRaylib::CrearMotor(screenW, screenH, "BommbaMia");
    GLFWwindow* window = motorRaylib.getMotorDeJuego().getWindow();

    // Resetear todas las acciones al inicio del ciclo
    inputMap["moveRight"] = false;
    inputMap["moveLeft"]  = false;
    inputMap["moveUp"]    = false;
    inputMap["moveDown"]  = false;
    inputMap["enter"]     = false;
    inputMap["placeBomb"] = false;
    inputMap["pause"]     = false;

    // ========================
    // --- Entrada de Teclado ---
    // ========================
    // Movimiento continuo
    inputMap["moveRight"] = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
    inputMap["moveLeft"]  = (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    inputMap["moveUp"]    = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
    inputMap["moveDown"]  = (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);

    // --- DETECCIÓN ÚNICA PARA ENTER (teclado) ---
    if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS) {
        if (!teclaEnter_presionada) {  // Si no estaba presionada previamente
            teclaEnter_presionada = true;
            inputMap["enter"] = true;
        }
    } else {
        teclaEnter_presionada = false;
    }

    // --- DETECCIÓN ÚNICA PARA PLACEBOMB (teclado, SPACE) ---
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        if (!teclaEspacio_presionada) {
            teclaEspacio_presionada = true;
            inputMap["placeBomb"] = true;
        }
    } else {
        teclaEspacio_presionada = false;
    }

    // --- DETECCIÓN ÚNICA PARA PAUSE (teclado, P) ---
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
        if (!teclaPause_presionada) {
            teclaPause_presionada = true;
            inputMap["pause"] = !inputMap["pause"];
        }
    } else {
        teclaPause_presionada = false;
    }

    // =====================================
    // --- Entrada de Gamepad/Joystick  ---
    // =====================================
    if (glfwJoystickPresent(GLFW_JOYSTICK_1)) {
        // Si es reconocido como gamepad, usamos glfwGetGamepadState
        if (glfwJoystickIsGamepad(GLFW_JOYSTICK_1)) {
            GLFWgamepadstate state;
            if (glfwGetGamepadState(GLFW_JOYSTICK_1, &state)) {
                const float deadzone = 0.2f;  // Zona muerta para evitar movimientos accidentales

                // Movimiento continuo (ejes del stick izquierdo)
                if (state.axes[GLFW_GAMEPAD_AXIS_LEFT_X] > deadzone)
                    inputMap["moveRight"] = true;
                else if (state.axes[GLFW_GAMEPAD_AXIS_LEFT_X] < -deadzone)
                    inputMap["moveLeft"] = true;
                
                // Para el eje Y (generalmente invertido en gamepads)
                if (state.axes[GLFW_GAMEPAD_AXIS_LEFT_Y] < -deadzone)
                    inputMap["moveUp"] = true;
                else if (state.axes[GLFW_GAMEPAD_AXIS_LEFT_Y] > deadzone)
                    inputMap["moveDown"] = true;

                // --- DETECCIÓN ÚNICA PARA ENTER (gamepad, botón B) ---
                if (state.buttons[GLFW_GAMEPAD_BUTTON_B] == GLFW_PRESS) {
                    if (!botonB_presionado) {
                        botonB_presionado = true;
                        inputMap["enter"] = true;
                    }
                } else {
                    botonB_presionado = false;
                }

                // --- DETECCIÓN ÚNICA PARA PLACEBOMB (gamepad, botón A) ---
                if (state.buttons[GLFW_GAMEPAD_BUTTON_A] == GLFW_PRESS) {
                    if (!botonA_presionado) {
                        botonA_presionado = true;
                        inputMap["placeBomb"] = true;
                    }
                } else {
                    botonA_presionado = false;
                }

                // --- DETECCIÓN ÚNICA PARA PAUSE (gamepad, botón START) ---
                if (state.buttons[GLFW_GAMEPAD_BUTTON_START] == GLFW_PRESS) {
                    if (!botonStart_presionado) {
                        botonStart_presionado = true;
                        inputMap["pause"] = !inputMap["pause"];
                    }
                } else {
                    botonStart_presionado = false;
                }
            }
        }
        // Fallback: el joystick está presente pero NO es reconocido como gamepad.
        else {
            int axisCount = 0;
            const float* axes = glfwGetJoystickAxes(GLFW_JOYSTICK_1, &axisCount);
            const float deadzone = 0.2f;
            if (axisCount >= 2) { // Verificar que existan al menos 2 ejes
                if (axes[0] > deadzone)
                    inputMap["moveRight"] = true;
                else if (axes[0] < -deadzone)
                    inputMap["moveLeft"] = true;

                if (axes[1] < -deadzone)
                    inputMap["moveUp"] = true;
                else if (axes[1] > deadzone)
                    inputMap["moveDown"] = true;
            }

            int buttonCount = 0;
            const unsigned char* buttons = glfwGetJoystickButtons(GLFW_JOYSTICK_1, &buttonCount);
            // Asumir mapeos genéricos para un joystick:
            if (buttonCount > 0) {
                // Suponiendo que el botón 0 es para colocar bomba (equivalente a A)
                if (buttons[0] == GLFW_PRESS) {
                    if (!botonA_presionado) {
                        botonA_presionado = true;
                        inputMap["placeBomb"] = true;
                    }
                } else {
                    botonA_presionado = false;
                }
            }
            if (buttonCount > 1) {
                // Suponiendo que el botón 1 es para "enter" (equivalente a B)
                if (buttons[1] == GLFW_PRESS) {
                    if (!botonB_presionado) {
                        botonB_presionado = true;
                        inputMap["enter"] = true;
                    }
                } else {
                    botonB_presionado = false;
                }
            }
            if (buttonCount > 2) {
                // Suponiendo que el botón 2 es para pausar (equivalente a START)
                if (buttons[2] == GLFW_PRESS) {
                    if (!botonStart_presionado) {
                        botonStart_presionado = true;
                        inputMap["pause"] = !inputMap["pause"];
                    }
                } else {
                    botonStart_presionado = false;
                }
            }
        }
    }

    // ===============================
    // --- Envío de Eventos ---
    // ===============================
    if (eventSystem) {
        if (inputMap["moveRight"]) eventSystem->triggerEvent(EventType::MOVE_RIGHT, player);
        if (inputMap["moveLeft"])  eventSystem->triggerEvent(EventType::MOVE_LEFT, player);
        if (inputMap["moveUp"])    eventSystem->triggerEvent(EventType::MOVE_UP, player);
        if (inputMap["moveDown"])  eventSystem->triggerEvent(EventType::MOVE_DOWN, player);
        if (inputMap["placeBomb"]) eventSystem->triggerEvent(EventType::PLACE_BOMB, player);
        if (inputMap["enter"])     eventSystem->triggerEvent(EventType::ENTER, player);
        if (inputMap["pause"])     eventSystem->triggerEvent(EventType::PAUSE, player);
    }
}

const std::unordered_map<std::string, bool>& InputSystem::getInputMap() const {
    return inputMap;
}
