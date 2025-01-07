#pragma once

#include <string>
#include <unordered_map>
#include <fmod_studio.hpp>

/*------------------ COMPONENTES DE SONIDO ------------------
 * Este componente se utiliza para reproducir sonidos en el juego.
 * Define la ruta del evento de FMOD, el volumen, los parámetros personalizados
 * y si el sonido debe reproducirse una vez o en bucle.
 */

struct soundComponent {
    std::string eventPath;                           // Ruta del evento de FMOD (por ejemplo: "event:/Explosion")
    bool playOnce{false};                            // Indica si el sonido debe reproducirse una vez
    bool looping{false};                             // Indica si el sonido debe repetirse en bucle
    bool isPlaying{false};                           // Estado del sonido (si está activo o no)
    float volume{1.0f};                              // Volumen del sonido (0.0f a 1.0f)
    std::unordered_map<std::string, float> parameters; // Parámetros del evento (ej.: posición, intensidad, etc.)
    FMOD::Studio::EventInstance *eventInstance{nullptr}; // Puntero a la instancia del evento activo

    // Método para configurar un parámetro
    void setParameter(const std::string &name, float value) {
        parameters[name] = value;
        if (eventInstance) {
            eventInstance->setParameterByName(name.c_str(), value);
        }
    }

    // Método para obtener el valor de un parámetro
    float getParameter(const std::string &name) const {
        auto it = parameters.find(name);
        return (it != parameters.end()) ? it->second : 0.0f;
    }
};
