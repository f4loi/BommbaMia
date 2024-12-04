#ifndef COMPONENTS_H
#define COMPONENTS_H

#include "raylib.h" // Para usar `Color`

struct fisicaComponent
{
    float x{}, y{}, z{};    // Posición
    float vx{}, vy{}, vz{}; // Velocidad
};

struct renderComponent
{
    float size{2.0f};   // Tamaño del cubo
    Color color{WHITE}; // Color del cubo
};

#endif // COMPONENTS_H
