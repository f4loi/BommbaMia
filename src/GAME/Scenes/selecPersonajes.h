#pragma once 
#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/AlmondSE/AlmondSE.h"          // Interfaz AlmondSE
#include "../../Sys/SoundSystem.h"
#include "../../Sys/FisicaSystem.h"
#include "../../Sys/InputSystem.h"


extern int numPlayers;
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
    Entity buscarSonido(int idSonido);
    void initBancos();
    void reset();


private:
    FisicaSystem physics;
    EntityManager em;                      // Administrador de entidades
    InputSystem inputSystem;               // Sistema de entrada

    bool setReset = false;                // Bandera para reiniciar el juego
    bool mouseReleased = true;            // Bandera para controlar el clic del ratón
    int contFrames = 0;
    bool boolRetraso = true;
    bool initBancosBool = true;
    bool boolEntidades = true;
    bool boolReset = true;
    bool boolClickPinta = false;
    bool boolClickPinta2 = false;
    bool boolClickPinta3 = false;
    bool boolClickPinta4 = false;
};

