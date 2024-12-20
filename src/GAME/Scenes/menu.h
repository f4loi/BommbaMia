#ifndef MENU_H
#define MENU_H
#include "escena.h"  
#include "sceneManager.h" 
#include <iostream>
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico


class Menu : public Escena
{
public:
    Menu();  // Constructor para inicializar el estado del juego
    ~Menu(); // Destructor para limpiar los recursos

/*
        Método: iniciarMenu
        -------------
        INICIALIZA LAS VARIABLES DEL MENU
    */
    void iniciarMenu(); // Método para iniciar el juego
    /*
        Método: bucleMenuUpdate
        -------------
        COntiene todas las funciones que actualizan el menu
    */
    void bucleMenuUpdate(); // Método para actualizar la escena
    /*
        Método: bucleMenuRender
        -------------
        COntiene todas las funciones de render del menu
    */
    void bucleMenuRender(); // Método para renderizar la escena


    int OpcionSeleccionada;
    int OpcionEnter;
    int UltimaOpcion;

/*CLASES VIRTUALES DE LA CLASE ESCENA SOBREESCRITAS*/
    void init() override {
        iniciarMenu();
    };
    void update() override {
        bucleMenuUpdate();
    };
    void render() override {
        bucleMenuRender();
    };
    


private:
                
};

#endif // MENU_H