#pragma once

// ================================================================
//                           INCLUDES
// ================================================================

// librerias esenciales
#include <vector>
#include <memory>
// Sistemas
#include "../../Sys/GameplaySystem.h"
#include "../../Sys/RenderSystem.h"
#include "../../Sys/IAsystem.h"
#include "../../Sys/FisicaSystem.h"
#include "../../Sys/BombSystem.h"
#include "../../Sys/InputSystem.h"
#include "../../Sys/EventSystem.h"
#include "../../Sys/MapSystem.h"
// Escena
#include "../../GAME/Scenes/escena.h"
#include "../../GAME/Scenes/sceneManager.h"
// musica
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"

class Pintura : public Escena
{
private:
    // sistemas
    ElMotorRaylib &motorRaylib;
    BombSystem bombSystem;
    GameplaySystem gameplay;
    RenderSystem renderSys;
    EntityManager em;
    std::shared_ptr<AlmondSE> soundEngine;
    FisicaSystem physics;
    IASystem iaSystem;
    InputSystem inputSystem;
    MapSystem mapSystem;
    EventSystem eventSystem;

    bool jugando;
    int seleccionActual;
    float tiempoRestante;
    int minutosDeJuego;
    int contadorCuadrosJuego;
    const int cuadrosMaximosJuego = 10800;
    bool compruebaJuego;
    bool segundosIniciales = true;
    int contadorCuadrosSegundosIniciales = 0;
    const int cuadrosSegundosIniciales = 180;
    bool perdido;
    bool animacion;

public:
    // Constructor
    Pintura(ElMotorRaylib &motorRaylib, std::shared_ptr<AlmondSE> soundEngine);
    // Destructor
    ~Pintura();

    // Funciones de la escena
    void init();
    void reset();
    void update() override
    {
        buclePinturaUpdate();
    };
    void render() override
    {
        buclePinturaRender();
    };

    // funciones auxiliares
    void iniciarEntidades();
    void iniciarIA();
    void iniciarMap();
    void buclePinturaUpdate();
    void buclePinturaRender();
    void comprobarEscena(EntityManager &, Entity &);
    void configurarEventos();
    bool getTiempo();
};