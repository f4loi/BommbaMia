#ifndef INPUTSYSTEM_H
#define INPUTSYSTEM_H

#include "../AlmondGE/EntityManager.h"
#include "EventSystem.h"
#include <unordered_map>
#include <string>
#include "../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico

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

    // Variables de estado para evitar múltiples detecciones en teclado
    bool teclaEnter_presionada = false;
    bool teclaEspacio_presionada = false;
    bool teclaPause_presionada = false;

    // Variables de estado para evitar múltiples detecciones en gamepad
    bool botonA_presionado = false;
    bool botonB_presionado = false;
    bool botonStart_presionado = false;
};

#endif // INPUTSYSTEM_H
