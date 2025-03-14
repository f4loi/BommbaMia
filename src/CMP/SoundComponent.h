#pragma once

#include <unordered_map>

struct SoundEvent {
    std::string eventPath;                             // Ruta del evento de FMOD (por ejemplo: "event:/Explosion")
    bool playOnce{false};                              // Indica si se debe reproducir una sola vez
    bool looping{false};                               // Indica si el sonido se repite en bucle
    bool isPlaying{false};                             // Estado de reproducción del sonido
    float volume{1.0f};                                // Volumen del sonido (0.0f a 1.0f)
    std::unordered_map<std::string, float> parameters; // Parámetros personalizados (ej.: posición, intensidad, etc.)

    void setParameter(const std::string &name, float value) {
        parameters[name] = value;
    }

    float getParameter(const std::string &name) const {
        auto it = parameters.find(name);
        return (it != parameters.end()) ? it->second : 0.0f;
    }
};

struct soundComponent {
    // Contenedor de eventos de sonido asociados a la entidad
    std::vector<SoundEvent> events;

    // Agregar un nuevo evento de sonido
    void addSoundEvent(const SoundEvent &event) {
        events.push_back(event);
    }

    // Puedes implementar métodos para remover o buscar un evento por su eventPath o un ID personalizado
    // Por ejemplo, para buscar el primer evento con cierta ruta:
    SoundEvent* getSoundEvent(const std::string &eventPath) {
        for (auto &event : events) {
            if (event.eventPath == eventPath)
                return &event;
        }
        return nullptr;
    }
};

