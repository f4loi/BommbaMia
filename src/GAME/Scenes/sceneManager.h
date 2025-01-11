#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H
#include "escena.h" 
#include <string>


class SceneManager
{
public:
 
  /*
        Constructor: SceneManager
        -------------------
        Inicializa el manegador de escenas
    */
    SceneManager();

    /*
        Destructor: ~SceneManager
        -------------------
        Libera los recursos asociados al SceneManager
    */
    ~SceneManager();

    /*
        metodo: actualizar
        -------------------
        LLama al update de la escena actual
    */
    void actualizar();
    /*
        metodo: renderizar
        -------------------
        LLama al render de la escena actual
    */
    void renderizar();
    /*
        metodo: GetAnterior
        -------------------
        Devuelve que estado habia antes del actual
    */
    int GetAnterior();

    /*
        metodo: GetAnterior
        -------------------
        POne el estado anterior al que le pasemos
    */
    void SetAnterior(int estadoAR);

    void cambiarEstado(std::string);
    Escena* ActualmenteUsada;
    int estado;
    int estadoAnterior;
    
private:
    std::string est;


};

#endif 