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

    void cambiarEstado(std::string);
    Escena* ActualmenteUsada;
    int estado;
private:
    std::string est;


};

#endif 