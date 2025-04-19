#include "sceneManager.h"

/* ===================== CONSTRUCTOR Y DESTRUCTOR ===================== */

/*
    SceneManager::SceneManager
    -------------
   
*/
    SceneManager::SceneManager()
    {
        est= "Intro";
        estado = 2;
        estadoAnterior = 2;
        ActualmenteUsada = nullptr;
    }


/*
    SceneManager::~SceneManager
    --------------
    
*/
    SceneManager::~SceneManager()
    {
        
    }

//funcion para cambiar los estados
    void SceneManager::cambiarEstado(std::string estadoRecibido) {
        if(estadoRecibido=="Menu"){
            //this->ActualmenteUsada = menu;
            est= "Menu";
            estado = 0;
        }
        
        if(estadoRecibido=="Juego"){
        // this->ActualmenteUsada = juego;
            est= "Juego";
            estado = 1;
        }
         if(estadoRecibido=="Intro"){
        // this->ActualmenteUsada = juego;
            est= "Intro";
            estado = 2;
        }
        if(estadoRecibido=="Ajustes"){
        // this->ActualmenteUsada = juego;
            est= "Ajustes";
            estado = 3;
        }
        if(estadoRecibido=="Seleccion")
        {
            est="Seleccion";
            estado=4;
        }
        if(estadoRecibido=="Pintura")
        {
            est="Pintura";
            estado=5;
        }
        if(estadoRecibido=="GameOver")
        {
            est="GameOver";
            estado=6;
        }
        if(estadoRecibido=="Win")
        {
            est="Win";
            estado=7;
        }
        if(estadoRecibido=="Controles")
        {
            est="Controles";
            estado=8;
        }
        if(estadoRecibido=="SelecPersonajes")
        {
            est="SelecPersonajes";
            estado=9;
        }
    }

    void SceneManager::actualizar() {
        if (ActualmenteUsada) {
            ActualmenteUsada->update(); // Actualiza la escena actual
        }
    }

    void SceneManager::renderizar() {
        if (ActualmenteUsada) {
            ActualmenteUsada->render(); // Renderiza la escena actual
        }
    }

    int SceneManager::GetAnterior(){
        return estadoAnterior;
    }

    void SceneManager::SetAnterior(int estadoAR){
        estadoAnterior = estadoAR;
    }
