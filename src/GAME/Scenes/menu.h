#ifndef MENU_H
#define MENU_H

#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h"
#include "../../Sys/FisicaSystem.h"
#include "../../ENGINES/AlmondSE/AlmondSE.h"
#include "../../Sys/SoundSystem.h"
#include <memory>

class Menu : public Escena
{
public:
    Menu();
    ~Menu();

    // Métodos principales
    void iniciarMenu();     // Inicializa las variables del menú
    void bucleMenuUpdate(); // Actualiza el menú
    void bucleMenuRender(); // Renderiza el menú

    // Métodos virtuales de Escena sobrescritos
    void init() override
    {
        iniciarMenu();
    };
    void initSonidos();
    Entity buscarSonido(int idSonido);
    void update() override
    {
        bucleMenuUpdate();
    };
    void render() override
    {
        bucleMenuRender();
    };


private:
    EntityManager em;                      // Administrador de entidades
    std::unique_ptr<AlmondSE> almondSound; // Motor de sonido
    std::unique_ptr<SoundSystem> soundSystem; // Motor de sonido
    FisicaSystem physics;
    bool mouseReleased = true;
    int contFrames = 0;
    int botonActivo = 1;
    

    void manejarClicBoton(); // Manejar acciones de clics
};

#endif // MENU_H
