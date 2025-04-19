#ifndef ALMONDENTIDADLUZ_H
#define ALMONDENTIDADLUZ_H
#include "AlmondEntidad.h"
#include "AlmondShader.h"
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

//#include "AlmondNode.h"
class AlmondNode;

class AlmondEntidadLuz : public AlmondEntidad
{
public:
    AlmondEntidadLuz();
    ~AlmondEntidadLuz();

    // Métodos virtuales de Escena sobrescritos
    void dibujar(const glm::mat4&, const glm::mat4& , const glm::mat4&, const glm::vec3&,std::vector<AlmondNode*>  ) override;
    void setIntensidad (glm::vec3);
    glm::vec3 getIntensidad ();
    void cargarShadersLuz(AlmondShader* SFV, AlmondShader* SLYF, AlmondShader* SF);
    void inicializarCuboLuz();
    void crearPrograma();   //crea el programa usando los shaders

    // Configuración rápida
     // Configuradores específicos por tipo
     void ConfigurarLuzDireccional(glm::vec3 direccion, glm::vec3 color, float ambStrength, float diffStrength, float specStrength);
     void ConfigurarLuzPuntual(glm::vec3 posicion, glm::vec3 color, float ambStrength, float diffStrength, float specStrength,
                                float atenCte, float atenLineal, float atenCuadrat);
     void ConfigurarLuzSpot(glm::vec3 posicion, glm::vec3 direccion, glm::vec3 color, float ambStrength, float diffStrength, float specStrength,
                            float atenCte, float atenLineal, float atenCuadrat, float apertura, float penumbra); 

    // Setters
    void setPosicion(glm::vec3 luzPos);
    void setDireccion(glm::vec3 dir);
    void setAmbientStrength(float ambStrength);
    void setDiffuseStrength(float diffStrength);
    void setSpecularStrength(float specStrength);

    void setAtenCte(float value);
    void setAtenLineal(float value);
    void setAtenCuadrat(float value);

    void setApertura(float angle);
    void setPenumbra(float angle);

    void setTipoLuz(int tipo);

    // Getters
    glm::vec3 getPosicion();
    glm::vec3 getDireccion();
    float getAmbientStrength();
    float getDiffuseStrength();
    float getSpecularStrength();

    float getAtenCte();
    float getAtenLineal();
    float getAtenCuadrat();

    float getApertura();
    float getPenumbra();

    int getTipoLuz();

    

    //shaders que tendra la luz
    AlmondShader* shaderFiguraVertex; //este es un VERTEX SHADER para poder pintar el cubo
    AlmondShader* shaderLuzYFigura; // este shader sera tanto para la propia luz como para la figura FRAGMENT SHADER
    AlmondShader* shaderFigura; //este shader sera el que tenga el cubo que veremos en la pantalla, representando la luz FRAGMENT SHADER
    GLuint shaderProgram; //es el programa creado con los shaders
    GLuint shaderProgramCUBO; //es el programa creado con los shaders

    unsigned int lightVAO, lightVBO;
    
    

private:
    glm::vec3 intensidad; // es un vec3 porue tiene RGB
    glm::vec3 posicion; //posicion donde se encuentra la luz
    float ambientStrength;
    float diffuseStrength;
    float specularStrength;
    glm::vec3 direccion;

    // Atenuación (para punto y foco)
    float atenCte;
    float atenLineal;
    float atenCuadrat;

    // Spotlight
    float apertura;      // cos(inner angle)
    float penumbra;      // cos(outer angle)

    int tipoLuz; // 0 = direccional, 1 = punto, 2 = spot
    
};

#endif 