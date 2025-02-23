#ifndef Pintura_H
#define Pintura_H

#include "../../Sys/GameplaySystem.h"
#include "../../Sys/RenderSystem.h"
#include "../../Sys/IAsystem.h"
#include "../../Sys/FisicaSystem.h"
#include "../../Sys/BombSystem.h"
#include "../../Sys/InputSystem.h"
#include "../../Sys/EventSystem.h"
#include "../../ENGINES/AlmondSE/FmodSoundEngine.h"
#include "../../GAME/Scenes/escena.h"
#include "../../GAME/Scenes/sceneManager.h"
#include "../../Sys/MapSystem.h"
// #include "../../Sys/Enemy.h"
#include <vector>
#include <memory> // Para std::unique_ptr

class Pintura : public Escena
{
private:
    ElMotorRaylib &motorRaylib;
    BombSystem bombSystem;
    GameplaySystem gameplay;
    RenderSystem renderSys;
    EntityManager em;
    std::shared_ptr<AlmondSE> soundEngine; // Usar un puntero único para AlmondSE
    FisicaSystem physics;
    IASystem iaSystem;
    InputSystem inputSystem;
    MapSystem mapSystem;
    EventSystem eventSystem;
    // Enemy enemy;

    bool jugando;
    int seleccionActual;
    float tiempoRestante;
    int minutosDePintura;
    int contadorCuadrosPintura;
    const int cuadrosMaximosPintura = 10800;
    bool compruebaPintura;
    bool segundosIniciales = true;
    int contadorCuadrosSegundosIniciales = 0;
    const int cuadrosSegundosIniciales = 180;
    bool perdido;
    bool animacion;
    bool pintura = true;
    int contNPC = 0;
    int contNPC2 = 0;
    int contNPC3 = 0;
    int contPlayer = 0;

    void manejarInput();

public:
    Pintura(ElMotorRaylib &motorRaylib, std::shared_ptr<AlmondSE> soundEngine);
    ~Pintura();

    void init();
    void reset();
    void iniciarEntidades();
    void iniciarIA();
    void iniciarTodo();
    void game();
    void buclePinturaUpdate();
    void buclePinturaRender();
    bool getTiempo();
    void comprobarEscena(EntityManager &em, Entity &p);
    void iniciarMap();
    void configurarEventos();
    int setGanador();
    void finalizarRonda(bool ganaJugador, int id);

    void probarPowerUp();

    // Implementaciones de funciones virtuales de Escena
    void update() override
    {
        buclePinturaUpdate();
    };
    void render() override
    {
        buclePinturaRender();
    };
};

#endif
