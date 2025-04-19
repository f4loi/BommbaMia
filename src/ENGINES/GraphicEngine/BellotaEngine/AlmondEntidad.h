#ifndef ALMONDENTIDAD_H
#define ALMONDENTIDAD_H

#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

class AlmondNode;
//#include "AlmondNode.h"

class AlmondEntidad {
public:
    
    virtual ~AlmondEntidad() = default;
    
    virtual void dibujar(const glm::mat4&, const glm::mat4&, const glm::mat4&, const glm::vec3&, std::vector<AlmondNode*> ) = 0;   // Se ejecuta al cargar la escena

    //funciones
    


private:

protected: // Para que las subclases puedan acceder a estas cosas, si queremos que sean globales
    
};

#endif