#pragma once 
#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/AlmondSE/AlmondSE.h"          // Interfaz AlmondSE
#include "../../Sys/SoundSystem.h"
#include "../../Sys/FisicaSystem.h"

class SelecPersonajes : public Escena
{
 public:
    SelecPersonajes();
    ~SelecPersonajes();

    void iniciarSelecPersonajes();     // Inicializa las variables del menú
    void bucleSelecPersonajesUpdate(); // Actualiza el menú
    void bucleSelecPersonajesRender(); // Renderiza el menú

    // Métodos virtuales de Escena sobrescritos
    void init() override
    {
        iniciarSelecPersonajes();
    };
    void update() override
    {
        bucleSelecPersonajesUpdate();
    };
    void render() override
    {
        bucleSelecPersonajesRender();
    };

    void cargarBancosSonido();
    void iniciarBotones();
    void manejarClicBoton();
    int getNumPlayers();
    void initPersonajes();


private:
    FisicaSystem physics;
    EntityManager em;                      // Administrador de entidades
    std::unique_ptr<SoundSystem> soundSystem; // Motor de sonido
    int numPlayers = 0;                   // Número de jugadores
    bool setReset = false;                // Bandera para reiniciar el juego
};

