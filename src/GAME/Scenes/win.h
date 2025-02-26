#pragma once

#include "escena.h"
#include "sceneManager.h"
#include <iostream>
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/GraphicEngine/GUIManager.h"

class Win : public Escena
{
public:
    Win(std::shared_ptr<AlmondSE> soundEngine); // Constructor para inicializar el estado del juego
    ~Win();                                     // Destructor para limpiar los recursos

    /*
        Método: iniciarWin
        -------------
        INICIALIZA LAS VARIABLES DEL MENU
    */
    void iniciarWin(); // Método para iniciar el juego

    /*
        Método: bucleWinUpdate
        -------------
        Contiene todas las funciones que actualizan el Win
    */
    void bucleWinUpdate(); // Método para actualizar la escena

    /*
        Método: bucleWinRender
        -------------
        COntiene todas las funciones de render del Win
    */
    void bucleWinRender(); // Método para renderizar la escena

    // CLASES VIRTUALES DE LA CLASE ESCENA SOBREESCRITAS

    void init() override
    {
        iniciarWin();
    };
    void update() override
    {
        bucleWinUpdate();
    };
    void render() override
    {
        bucleWinRender();
    };

    void manejarClicBoton();

private:
    std::shared_ptr<AlmondSE> soundEngine;
    GUIManager guiManager; // Administrador de la interfaz gráfica
};