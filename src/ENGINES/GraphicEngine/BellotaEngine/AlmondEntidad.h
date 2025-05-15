#ifndef ALMONDENTIDAD_H
#define ALMONDENTIDAD_H

#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

class AlmondNode;

//Clase virtual de la que pueden heredar los distintos tipos de entidades del proyecto
class AlmondEntidad {
public:
    
    /*
        Método: ~AlmondEntidad
        ---------------------------
        Destructor de la clase
    */
    virtual ~AlmondEntidad() = default;
    
    /*
        Método: dibujar
        ---------------------------
        Metodo de dibujado que heredan las clases de la entidad
        INPUTS:
            - matriz de transformación
            - matriz de vista
            - matriz de projection
            - posicion de la camara
            - vector con las luces del juego
    */
    virtual void dibujar(const glm::mat4&, const glm::mat4&, const glm::mat4&, const glm::vec3&, std::vector<AlmondNode*> ) = 0;   // Se ejecuta al cargar la escena

   
    


private:

protected: // Para que las subclases puedan acceder a estas cosas, si queremos que sean globales
    
};

#endif