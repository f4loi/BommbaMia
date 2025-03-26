#ifndef ALMONDMATERIAL_H
#define ALMONDMATERIAL_H
#include <vector>
#include <string>      // Para std::string
#include <iostream>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>
#include "AlmondRecurso.h"
#include "AlmondTextura.h"

//librerias assimp
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

//para cargar materiales podemos hacer un archivo .json, guardar los valores y el nombre para el material(cargariamos todo al inicio) y luego asignar esos materiales a los modelos que queramos
class AlmondMaterial : public AlmondRecurso
{
public:
    AlmondMaterial();
    ~AlmondMaterial();
    //constructor predefinido
    AlmondMaterial(const std::string& nombre);
    AlmondMaterial(const std::string& nombre, int num);
    void cargarFichero (const std::string& nombre) override; 
    void cargarMaterial(const std::string& ruta, glm::vec3 ambiente,glm::vec3 diffusea,glm::vec3 speculary, float shininessy, AlmondTextura* textura);
    void guardarSuTextura(AlmondTextura* te);
    glm::vec3 getColor();
    AlmondTextura* getTextura();
    glm::vec3 getAmbient();
    glm::vec3 getDiffuse();
    glm::vec3 getSpecular();
    float getShininess();

    //variables
    //Coeficientes luz
    //Recursos de textura
    glm::vec3 ambient;  // Ka - Color ambiental
    glm::vec3 diffuse;  // Kd - Color difuso
    glm::vec3 specular; // Ks - Color especular
    float shininess;    // Ns - Brillo
    AlmondTextura* textura; //textura del material

    //mas variables pero del archivo mtl, no se si seran necesarias
    glm::vec3 emissive;   // Ke - Color emisivo
    float opacity;        // d - Opacidad
    int illumModel;       // illum - Modelo de iluminación


private:

    
};

#endif 