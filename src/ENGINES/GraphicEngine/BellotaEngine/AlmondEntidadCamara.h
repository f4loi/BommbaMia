#ifndef ALMONDENTIDADCAMARA_H
#define ALMONDENTIDADCAMARA_H
#include "AlmondEntidad.h"
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

//#include "AlmondNode.h"
class AlmondNode;

class AlmondEntidadCamara : public AlmondEntidad
{
public:
    AlmondEntidadCamara();
    ~AlmondEntidadCamara();

    // Métodos virtuales de Escena sobrescritos
    void dibujar(const glm::mat4&, const glm::mat4& , const glm::mat4& , const glm::vec3&, std::vector<AlmondNode*> ) override;
    
    //bool esPerspectiva;
    //float izquierda, derecha, inferior, superior, cercano, lejano; //cercano, lejano ....
    float fovy;              // Campo de visión
    bool esPerspectiva;      // Modo de proyección (perspectiva/ortográfica)
    glm::vec3 target;
    glm::vec3 up;
    glm::vec3 posicion;
    //meter la position tambien, porque sera mas comodo--------------------------------------------------------------

    // Métodos de configuración
    void setFov(float fov);
    void setModoPerspectiva(bool perspectiva);
    void setTarget(glm::vec3 targetn);
    void setUp(glm::vec3 upn);
    void setPosicion(glm::vec3 campos);
    glm::vec3 getTarget();
    glm::vec3 getUp();
    glm::vec3 getPosicion();
    float getFov();
    glm::mat4 getMatrizDeVista();
    glm::mat4 getMatrizDeProjection();
    // Obtener matriz de vista
    //glm::mat4 getViewMatrix(const glm::mat4& tranf) const;
    void ConfigurarCamara(glm::vec3 targetn, glm::vec3 upn, float fov, bool pers, glm::vec3 campos);
    

private:
    
    
};

#endif 