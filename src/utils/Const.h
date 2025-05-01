#pragma once

#include "miVector3.h"
#include "miVector2.h"


//================================================================ MOTOR GRAFICO ================================================================
constexpr int TileY = 0;

//===================TAMAÑO CUBO===================
constexpr float size = 2.0f;

//===================MAPA==========================
constexpr float tileSize = 2.0f; // Tamaño de cada tile
constexpr int gridWidth = 13;    // Número de tiles en la anchura
constexpr int gridHeight = 11;   // Número de tiles en la altura

const MiVector3 SUELO_CENTER{14.0f, -0.05f, 10.0f};
const MiVector2 SUELO_SIZE2{35.0f, 35.0f};

//===================HUD=======================
const MiVector2 arriba_izquierda{20, 320};
const MiVector2 arriba_derecha{110, 320};
const MiVector2 abajo_izquierda{70, 420};
const MiVector2 abajo_derecha{160, 420};

//===================CUADRICULA=======================
constexpr float startX = -1.0f; // Origen en X (sin desplazamiento en este caso)
constexpr float startZ = -1.0f; // Origen en Z (sin desplazamiento en este caso)



//================================================================ JUEGO ================================================================
constexpr int screenW = 1280; // Ancho de la pantalla
constexpr int screenH = 720;  // Alto de la pantalla

//================================================================ BombSys ================================================================
constexpr float sizeBomba = 1.0f;
constexpr float explosionDuration = 1.0f;
constexpr int bombsPlaced = 0;
constexpr float lifetime = 3.0f;

//================================================================ ID TIPOS ================================================================
constexpr int SOLIDO = 1;
constexpr int DESTRUIBLE = 2;  
constexpr int ESQUINAS = 9;
constexpr int POWERUP = 100;
constexpr int BOMBA = 7;
constexpr int FUEGO = 30;

//================================================================ IA ================================================================

constexpr int D_MAX = 10;
constexpr int V_MAX = 200;
constexpr int B_MAX = 70;
constexpr int P_MAX = 20;