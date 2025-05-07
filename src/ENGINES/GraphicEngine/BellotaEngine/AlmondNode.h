#ifndef ALMONDNODE_H
#define ALMONDNODE_H

#include <vector>
#include <memory>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

#include "AlmondEntidad.h"
#include "AlmondEntidadLuz.h"
#include "AlmondEntidadCamara.h"
//#include "AlmondEntidadModelo.h"
class AlmondEntidadModelo;
class AlmondEntidadAnimacion;

class AlmondNode {
public:
    //AlmondEntidad* entidad;
    std::unique_ptr<AlmondEntidad> entidad;
    std::vector<AlmondNode*> hijos;
    AlmondNode* padre;
    int id;

    //variables para las transformaciones
    glm::vec3 traslacion;
    glm::vec3 rotacion;
    glm::vec3 escalado;
    glm::mat4 matrixTranf;
    bool actualizarMatriz; //variable para saber si se han cambiado y mejorar eficiencia

    //funciones clasicas
    AlmondNode();
    ~AlmondNode();
    AlmondNode(int );

    //funciones
    void addHijo(AlmondNode *);
    void quitarHijo(AlmondNode *);
    bool setEntidad (std::unique_ptr<AlmondEntidad>);
    AlmondEntidad *getEntidad ();
    AlmondNode *getPadre ();
    glm::mat4 calcularMatriz();  // Calcular la matriz de transformación
    void recorrer(glm::mat4 matrizAcum, glm::mat4 view, glm::mat4 projection, const glm::vec3& campos, std::vector<AlmondNode*> luces);  // Recorrer y aplicar transformaciones
    void setTraslacion (glm::vec3);
    void setRotacion (glm::vec3);
    void setEscalado (glm::vec3);
    void trasladar (glm::vec3);
    void rotar (glm::vec3);
    void escalar (glm::vec3);
    glm::vec3 getTraslacion ();
    glm::vec3 getRotacion ();
    glm::vec3 getEscalado ();
    void setMatrizTransf (glm::mat4);
    glm::mat4 getMatrizTransf ();

    void propagarActualizacion();

    void printMatrix(const glm::mat4& matrix);

    //getters bounding box
    glm::vec3 getCentroBoundingBox() const;
    float getTamanyoBoundingBox() const;
    glm::vec3 getMinVertex() const;
    glm::vec3 getMaxVertex() const;

    void setSepinta(bool ajuste);
    bool getSepinta();
    void setTile(int x, int y);
    bool getTile();

private:
    //variable para pintar o no uno si no queremos
    bool Sepinta;
    bool EsunTile;
    int posTileX, posTileY;
};

#endif