#ifndef Pintura_H
#define Pintura_H

#include "../../utils/iaManager.h"
#include "../../Sys/GameplaySystem.h"
#include "../../Sys/RenderSystem.h"
#include "../../Sys/IAsystem.h"
#include "../../Sys/FisicaSystem.h"
#include "../../Sys/BombSystem.h"
#include "../../Sys/InputSystem.h"
#include "../../Sys/EventSystem.h"
#include "../../Sys/SoundSystem.h"
#include "../../GAME/Scenes/escena.h"
#include "../../GAME/Scenes/sceneManager.h"
#include "../../Sys/MapSystem.h"
#include "../../utils/Scheduler/Scheduler.h"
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
    FisicaSystem physics;
    IASystem iaSystem;
    InputSystem inputSystem;
    MapSystem mapSystem;
    EventSystem eventSystem;
    std::unique_ptr<SoundSystem> soundSystem;
    Scheduler scheduler;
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
    int contPlayer = 0;
    int contNpc = 0;
    int contNpc2 = 0;
    int contNpc3 = 0;
    bool boolEntidades = false;
    bool boolPinturaReset = false;

    void manejarInput();

public:
    Pintura(ElMotorRaylib &motorRaylib);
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
    void comprobarEscena();
    void iniciarMap();
    void configurarEventos();
    int setGanador();

    void init1player();
    void init2players();
    void init3players();
    void init4players();
    void initNPCs();
    Entity buscarSonido(int idSonido);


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
