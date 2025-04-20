#ifndef ALMONDENTIDADMODELO_H
#define ALMONDENTIDADMODELO_H
#include "AlmondEntidad.h"
//#include "AlmondMalla.h"
#include "AlmondTextura.h"
#include "AlmondGestorRecursos.h"
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

//librerias assimp
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

//#include "AlmondNode.h"
class AlmondNode;
class AlmondMalla;

class AlmondEntidadModelo : public AlmondEntidad
{
public:
    AlmondEntidadModelo();
    ~AlmondEntidadModelo();

    // Métodos virtuales de Escena sobrescritos
    void dibujar(const glm::mat4&, const glm::mat4&, const glm::mat4&, const glm::vec3&, std::vector<AlmondNode*>) override;
    void cargarModelo(const std::string&, AlmondGestorRecursos* gestor);
    void cargarTextura(const std::string&, AlmondGestorRecursos* gestor);
    std::vector<AlmondMalla*> mallas;  // Ahora contiene punteros a AlmondMalla
    void guardarGestor(AlmondGestorRecursos* gestor);// guardo el gestor para poder usarlo luego

    bool cargado;
    bool getCargado();

    AlmondGestorRecursos* gestorGuardado;

     //getters bounding box
     glm::vec3 getCentroBoundingBox() const;
     float getTamanyoBoundingBox() const;
     glm::vec3 getMinVertex() const;
     glm::vec3 getMaxVertex() const;


private:

    
    
};

#endif 