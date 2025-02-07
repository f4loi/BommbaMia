#ifndef EVENTSYSTEM_H
#define EVENTSYSTEM_H

#include <unordered_map>
#include <vector>
#include <functional>
#include "../AlmondGE/EntityManager.h"

// Define los tipos de evento según las necesidades del juego
enum class EventType {
    MOVE_RIGHT,
    MOVE_LEFT,
    MOVE_UP,
    MOVE_DOWN,
    PLACE_BOMB,
    PAUSE,
    CUSTOM_TRIGGER // Puedes agregar más eventos personalizados
};

class EventSystem {
public:
    // Tipo de callback: recibe la entidad afectada por el evento
    using EventCallback = std::function<void(Entity&)>;

    // Registra una función callback para un tipo de evento
    void subscribe(EventType eventType, EventCallback callback);

    // Dispara el evento de forma inmediata: se invocan todos los callbacks registrados
    void triggerEvent(EventType eventType, Entity& entity);

    // Método opcional para limpiar todas las suscripciones
    void clear();

private:
    // Mapa de eventos a vectores de callbacks
    std::unordered_map<EventType, std::vector<EventCallback>> listeners;
};

#endif // EVENTSYSTEM_H
