#ifndef INTRO_H
#define INTRO_H
#include "escena.h"  
#include "sceneManager.h" 
#include <iostream>
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../Sys/SoundSystem.h"

class Intro : public Escena
{
public:
    Intro();  // Constructor para inicializar el estado del juego
    ~Intro(); // Destructor para limpiar los recursos

/*
        Método: iniciarIntro
        -------------
        INICIALIZA LAS VARIABLES DEL MENU
    */
    void iniciarIntro(); // Método para iniciar el juego
    /*
        Método: bucleIntroUpdate
        -------------
        Contiene todas las funciones que actualizan el Intro
    */
    void bucleIntroUpdate(); // Método para actualizar la escena
    /*
        Método: bucleMenuRender
        -------------
        COntiene todas las funciones de render del menu
    */
    void bucleIntroRender(); // Método para renderizar la escena

    bool isFinished(); // Indica si la intro ha terminado
    

/*CLASES VIRTUALES DE LA CLASE ESCENA SOBREESCRITAS*/
    void init() override {
        iniciarIntro();
    };
    void update() override {
        bucleIntroUpdate();
    };
    void render() override {
        bucleIntroRender();
    };
    
   

private:
    float alpha = 0.0f; // Controla la opacidad de las transiciones
    bool fadingIn = true; // Indica si la intro está en transición de entrada
    bool logoVisible = true; // Indica si el logo inicial todavía está visible
    std::unique_ptr<SoundSystem> soundSystem;
    EntityManager em;

    //pantalla de carga
    std::vector<std::string> rutasParaCargar;
    bool recursosCargados = false;
    size_t indiceCarga;
    bool pantallasDeCarga = false;

};

#endif 