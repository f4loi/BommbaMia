#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "EventSystem.h"
#include <unordered_map>
#include <unordered_set>
#include <string>
#include "../ENGINES/GraphicEngine/motorGrafico.h"

class InputSystem
{
public:
    InputSystem(EventSystem *eventSystem = nullptr);
    ~InputSystem();

    void actualizarInputMap(Entity &player);
    const std::unordered_map<std::string, bool> &getInputMap(Entity &player) const;
    int contarMandosConectados() const;
    

private:
    std::unordered_map<unsigned int, std::unordered_map<std::string, bool>> inputMaps;
    EventSystem *eventSystem;
    std::unordered_map<unsigned int, int> playerToJoystick;
    std::unordered_set<int> joystickAssigned;

    // Estado del teclado (solo para el primer jugador)
    bool teclaEnter_presionada = false;
    bool teclaEspacio_presionada = false;
    bool teclaPause_presionada = false;

    // Estado del joystick por jugador
    std::unordered_map<unsigned int, bool> botonA_presionado;
    std::unordered_map<unsigned int, bool> botonB_presionado;
    std::unordered_map<unsigned int, bool> botonStart_presionado;
};

#endif // INPUTSYSTEM_H
