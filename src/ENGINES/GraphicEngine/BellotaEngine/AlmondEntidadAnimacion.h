#ifndef ALMONDENTIDADANIMACION_H
#define ALMONDENTIDADANIMACION_H
//#include "AlmondEntidadModelo.h"
#include "AlmondEntidad.h"
#include "AlmondGestorRecursos.h"
#include "AlmondTextura.h"
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>
#include <unordered_map>
#include <string>

class AlmondNode;

class AlmondEntidadAnimacion : public AlmondEntidad {
public:

/*
        Método: AlmondEntidadAnimacion
        ---------------------------
        Constructor de la clase que hereda de entidad
    */
    AlmondEntidadAnimacion();
    /*
        Método: ~AlmondEntidadAnimacion
        ---------------------------
        Destructor de la clase
    */
    ~AlmondEntidadAnimacion();

     /*
        Método: dibujar
        ---------------------------
        Metodo de dibujado que hereda de la clases entidad
        INPUTS:
            - matriz de transformación
            - matriz de vista
            - matriz de projection
            - posicion de la camara
            - vector con las luces del juego
    */
    void dibujar(const glm::mat4&, const glm::mat4&, const glm::mat4&, const glm::vec3&, std::vector<AlmondNode*>) override;
     /*
        Método: actualizarAnimacion
        ---------------------------
        Metodo que recibe el tiempo de juego y calcula si se tiene que cambiar el modelo de la animacion basandose en los fps,se utiliza el valor de fps para la ajustar la velocidad de la animacion
        INPUTS:
            - tiempo de juego
    */
    void actualizarAnimacion(float deltaTime);
    /*
        Método: guardarGestor
        ---------------------------
        Funcion que recibe el gestor para guardarlo por si hay que buscar algun recurso
        INPUTS:
            - puntero al gestor de recursos
    */
    void guardarGestor(AlmondGestorRecursos* gestor);
    /*
        Método: getCargado
        ---------------------------
        Funcion que devuelve el booleano que indica si hay minimo una animacion cargada en la entidad
        OUTPUTS:
            - booleano esta cargado
    */
    bool getCargado();
    /*
        Método: cargarAnimacion
        ---------------------------
        Funcion que recibe el nombre con el que se guardara la animacion y los modelos que tiene esa animacion, usa el nombre como la clave para un unordered map con punteros a las mallas de la animacion
        INPUTS:
            - string del nombre de la animacion
            - vector de strings
    */
    void cargarAnimacion(const std::string& nombreAnim, const std::vector<std::string>& rutasFrames);
    /*
        Método: reproducirAnimacion
        ---------------------------
        Funcion que busca en el unordered map si existe alguna con su nombre y si es asi la activa. Empieza a reproducirla
        INPUTS:
            - string del nombre de la animacion
    */
    void reproducirAnimacion(const std::string& nombreAnim);
    /*
        Método: setFPS
        ---------------------------
        Funcion que recibe cuantos fps/velocidad se reproducira la animacion
        INPUTS:
            - float
    */
    void setFPS(float fps);
    /*
        Método: setLoop
        ---------------------------
        Funcion que indica si la animacion se reproduce en bucle o no
        INPUTS:
            - bool
    */
    void setLoop(bool loop);

private:
    // mapa con los nombre y 
    std::unordered_map<std::string, std::vector<AlmondMalla*>> animaciones;
    //nombre de la animacion que se esta repoduciendo
    std::string animacionActual;

    //tiempo para calcular el valor del frame en el que nos encontramos
    float tiempoAcumulado;
    //frame actual de la animacion
    int frameActual;
    //velocidad a la que se ve o cambia la animacion
    float fps;
    //variable para indicar si la animacion se reproduce en bucle
    bool loop;
    //variable que indica si hay una animacion cargada
    bool cargado;
    //puntero al gestor de recursos para obtener los necesarios
    AlmondGestorRecursos* gestorGuardado;
};

#endif