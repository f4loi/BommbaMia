#pragma once

#include "escena.h"
#include "sceneManager.h"
#include <iostream>
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/GraphicEngine/GUIManager.h"

class GameOver : public Escena
{
public:
    GameOver(std::shared_ptr<AlmondSE> soundEngine); // Constructor para inicializar el estado del juego
    ~GameOver();                                     // Destructor para limpiar los recursos

    /*
        Método: iniciarGameOver
        -------------
        INICIALIZA LAS VARIABLES DEL MENU
    */
    void iniciarGameOver(); // Método para iniciar el juego

    /*
        Método: bucleGameOverUpdate
        -------------
        Contiene todas las funciones que actualizan el GameOver
    */
    void bucleGameOverUpdate(); // Método para actualizar la escena

    /*
        Método: bucleGameOverRender
        -------------
        COntiene todas las funciones de render del GameOver
    */
    void bucleGameOverRender(); // Método para renderizar la escena

    // CLASES VIRTUALES DE LA CLASE ESCENA SOBREESCRITAS

    void init() override
    {
        iniciarGameOver();
    };
    void update() override
    {
        bucleGameOverUpdate();
    };
    void render() override
    {
        bucleGameOverRender();
    };

    void manejarClicBoton();

private:
    std::shared_ptr<AlmondSE> soundEngine;
    GUIManager guiManager; // Administrador de la interfaz gráfica
};