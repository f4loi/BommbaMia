#ifndef COMPONENTS_H
#define COMPONENTS_H

#include "raylib.h" // Para usar `Color`

struct fisicaComponent {
     float x{}, y{}, z{};    // Posición
    float vx{0.0f}, vy{}, vz{0.0f}; // Velocidad
    float ax{0.0f}, az{0.0f};       // Acceleracion
    static constexpr float MAX_V {0.4f};
};

struct renderComponent {
    float size{2.0f};   // Tamaño del cubo
    Color color{WHITE}; // Color del cubo
};

#endif // COMPONENTS_H
