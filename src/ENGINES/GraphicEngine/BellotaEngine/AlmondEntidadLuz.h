#ifndef ALMONDENTIDADLUZ_H
#define ALMONDENTIDADLUZ_H
#include "AlmondEntidad.h"
#include "AlmondShader.h"
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

class AlmondEntidadLuz : public AlmondEntidad
{
public:
    AlmondEntidadLuz();
    ~AlmondEntidadLuz();

    // Métodos virtuales de Escena sobrescritos
    void dibujar(const glm::mat4&, const glm::mat4& , const glm::mat4&, const glm::vec3&  ) override;
    void setIntensidad (glm::vec4);
    glm::vec4 getIntensidad ();
    void cargarShadersLuz(AlmondShader* SFV, AlmondShader* SLYF, AlmondShader* SF);
    void inicializarCuboLuz();
    void crearPrograma();   //crea el programa usando los shaders

    glm::vec4 intensidad; // es un vec4 porue tiene RGBA
    float apertura, atenAngular, atenCte, atenLineal, atenCuadrat;
    glm::vec3 posicion; //posicion donde se encuentra la luz

    //shaders que tendra la luz
    AlmondShader* shaderFiguraVertex; //este es un VERTEX SHADER para poder pintar el cubo
    AlmondShader* shaderLuzYFigura; // este shader sera tanto para la propia luz como para la figura FRAGMENT SHADER
    AlmondShader* shaderFigura; //este shader sera el que tenga el cubo que veremos en la pantalla, representando la luz FRAGMENT SHADER
    GLuint shaderProgram; //es el programa creado con los shaders
    GLuint shaderProgramCUBO; //es el programa creado con los shaders

    unsigned int lightVAO, lightVBO;
    
    

private:
    
    
};

#endif 