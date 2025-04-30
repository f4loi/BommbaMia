#pragma once

#include <unordered_map>
#include <vector>
#include <string>

/**
 * @brief Representa un evento de sonido.
 *
 * Esta estructura contiene la información necesaria para reproducir un evento de sonido
 * utilizando FMOD, incluyendo la ruta del evento, opciones de reproducción, volumen y parámetros personalizados.
 */
struct SoundEvent {
    std::string eventPath;  ///< Ruta del evento de FMOD (por ejemplo: "event:/Explosion").
    bool playOnce{false};   ///< Indica si el sonido se reproduce solo una vez.
    bool looping{false};    ///< Indica si el sonido se repite en bucle.
    bool isPlaying{false};  ///< Estado de reproducción del sonido.
    float volume{1.0f};     ///< Volumen del sonido (rango de 0.0f a 1.0f).
    std::unordered_map<std::string, float> parameters; ///< Parámetros personalizados (ej.: posición, intensidad, etc.).
    int soundId{0};         ///< Identificador del sonido en el sistema de audio.

    /**
     * @brief Establece un parámetro para el evento.
     *
     * @param name Nombre del parámetro.
     * @param value Valor a asignar al parámetro.
     */
    void setParameter(const std::string &name, float value) {
        parameters[name] = value;
    }

    /**
     * @brief Obtiene el valor de un parámetro.
     *
     * Busca el parámetro con el nombre especificado y retorna su valor.
     *
     * @param name Nombre del parámetro a buscar.
     * @return Valor del parámetro o 0.0f si no se encuentra.
     */
    float getParameter(const std::string &name) const {
        auto it = parameters.find(name);
        return (it != parameters.end()) ? it->second : 0.0f;
    }
};

/**
 * @brief Componente de sonido.
 *
 * Este componente permite asociar múltiples eventos de sonido a una entidad.
 * Cada evento se almacena en un contenedor, lo que permite gestionar de forma independiente
 * la reproducción, pausa y actualización de cada sonido.
 */
struct soundComponent {
    std::vector<SoundEvent> events; ///< Contenedor de eventos de sonido asociados a la entidad.

    /**
     * @brief Agrega un nuevo evento de sonido.
     *
     * @param event Evento de sonido a agregar.
     */
    void addSoundEvent(const SoundEvent &event) {
        events.push_back(event);
    }
    



    /**
     * @brief Busca un evento de sonido por su ruta.
     *
     * Itera sobre la lista de eventos y devuelve un puntero al primer evento
     * que coincida con la ruta especificada.
     *
     * @param eventPath Ruta del evento a buscar.
     * @return Puntero al evento si se encuentra; de lo contrario, nullptr.
     */
    SoundEvent* getSoundEvent(const std::string &eventPath) {
        for (auto &event : events) {
            if (event.eventPath == eventPath)
                return &event;
        }
        return nullptr;
    }
};
