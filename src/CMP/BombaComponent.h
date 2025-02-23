#pragma once

#include <vector>

struct ExplosionRastro {
    float remainingTime;  // Tiempo restante para que el rastro desaparezca
    int tileX, tileZ;     // Coordenadas de la cuadrícula afectada
};

struct bombaComponent
{
    // Propiedades relacionadas con bombas
    bool isExploding{false};         // Indica si la bomba está en proceso de explosión
    float explosionDuration{1.0f};   // Duración en segundos de la explosión
    int expRange{3};                 // Rango de la explosión (en tiles)
    int maxBombs{3};                 // Máximo de bombas que la entidad puede colocar simultáneamente
    int bombsPlaced{0};              // Bombas actualmente colocadas por la entidad
    int ownerId{-1};                 // Identificador de la entidad que colocó la bomba
    float lifetime{3.0f};           // Tiempo de vida restante de la bomba
    bool explosionPropagated{false}; // Indica si la explosión ya se propagó
    int ContadorSegundos{0};
    float elapsedTime{0.0f};
    float tiempoTotalBomba{3.0f};
    std::vector<ExplosionRastro> explosionRastros;
    bool empujada{false};
    int TX{-2},TZ{-2};
};

