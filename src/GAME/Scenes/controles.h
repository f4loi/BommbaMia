#pragma once

#include "escena.h"
#include "sceneManager.h"
#include <iostream>
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../Sys/FisicaSystem.h"
#include "../../Sys/SoundSystem.h"

class Controles : public Escena
{
public:
    Controles();  // Constructor para inicializar el estado del juego
    ~Controles(); // Destructor para limpiar los recursos

    /*
        Método: iniciarWin
        -------------
        INICIALIZA LAS VARIABLES DEL MENU
    */
    void iniciarControles(); // Método para iniciar el juego

    /*
        Método: bucleWinUpdate
        -------------
        Contiene todas las funciones que actualizan el Win
    */
    void bucleControlesUpdate(); // Método para actualizar la escena

    /*
        Método: bucleWinRender
        -------------
        COntiene todas las funciones de render del Win
    */
    void bucleControlesRender(); // Método para renderizar la escena

    // CLASES VIRTUALES DE LA CLASE ESCENA SOBREESCRITAS

    void init() override
    {
        iniciarControles();
    };
    void update() override
    {
        bucleControlesUpdate();
    };
    void render() override
    {
        bucleControlesRender();
    };

    void manejarClicBoton();

private:
    EntityManager em;
    FisicaSystem physics;
    std::unique_ptr<SoundSystem> soundSystem;
};