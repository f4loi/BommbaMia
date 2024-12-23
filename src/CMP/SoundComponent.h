#pragma once

#include <string>

/*------------------ COMPONENTES DE SONIDO ------------------
 * Este componente se utiliza para reproducir sonidos en el juego.
 * Define la ruta del evento de FMOD, el volumen, y si el sonido debe
 * reproducirse una vez o en bucle.
 */

struct soundComponent {
    std::string eventPath; // Ruta del evento de FMOD (por ejemplo: "event:/Explosion")
    bool playOnce{false};  // Indica si el sonido debe reproducirse una vez
    bool looping{false};   // Indica si el sonido debe repetirse en bucle
    bool isPlaying{false}; // Estado del sonido (si está activo o no)
    float volume{1.0f};    // Volumen del sonido (0.0f a 1.0f)
};
