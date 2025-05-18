#ifndef JUEGO_H
#define JUEGO_H

#include "../../utils/iaManager.h"
#include "../../Sys/GameplaySystem.h"
#include "../../Sys/RenderSystem.h"
#include "../../Sys/IAsystem.h"
#include "../../Sys/FisicaSystem.h"
#include "../../Sys/BombSystem.h"
#include "../../Sys/InputSystem.h"
#include "../../Sys/EventSystem.h"
#include "../../GAME/Scenes/escena.h"
#include "../../GAME/Scenes/sceneManager.h"
#include "../../Sys/MapSystem.h"
#include "../../utils/Scheduler/Scheduler.h"
#include "../../Sys/SoundSystem.h"
#include "../../utils/CronoManager.h"
// #include "../../Sys/Enemy.h"
#include <vector>
#include <memory>

class Juego : public Escena
{
private:
    ElMotorRaylib &motorRaylib;
    BombSystem bombSystem;
    GameplaySystem gameplay;
    RenderSystem renderSys;
    EntityManager em;
    FisicaSystem physics;
    IASystem iaSystem;
    InputSystem inputSystem;
    MapSystem mapSystem;
    EventSystem eventSystem;
    Scheduler scheduler;
    std::unique_ptr<SoundSystem> soundSystem;

    //Enemy enemy;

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
    bool pintura = false;
    // int rondasGanadasPlayer = 0;
    int contNPC = 0;
    int contNPC2 = 0;
    int contNPC3 = 0;
    int contPlayer = 0;
    bool boolEntidades = false;
    bool boolInit = true;
    std::unordered_map<int, int> rondasPorEntidad;
   
    bool ganaJugador = false;

    void manejarInput();

public:
    Juego(ElMotorRaylib &motorRaylib);
    ~Juego();

    void init();
    void reset();
    void iniciarEntidades();
    void iniciarIA();
    void iniciarTodo();
    void game();
    void bucleJuegoUpdate();
    void bucleJuegoRender();
    bool getTiempo();
    void comprobarEscena(EntityManager &em);
    void iniciarMap();
    void configurarEventos();
    void iniciarRonda();
    void finalizarRonda(bool ganaJugador, int id);
    void comprobarJugadores();
    void resetModo();
    void initMotorMallas();

    void init1player();
    void init2players();
    void init3players();
    void init4players();
    void initNPCs();
    Entity buscarSonido(int id);

    void probarPowerUp();

    // Implementaciones de funciones virtuales de Escena
    void update() override
    {
        bucleJuegoUpdate();
    };
    void render() override
    {
        bucleJuegoRender();
    };
};

#endif