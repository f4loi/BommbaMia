#ifndef ALMONDTEXTURA_H
#define ALMONDTEXTURA_H
#include <vector>
#include <string>      // Para std::string
#include <iostream>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>
#include "AlmondRecurso.h"

//librerias assimp
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>



class AlmondTextura : public AlmondRecurso
{
public:
    AlmondTextura();
    ~AlmondTextura();
    //constructor predefinido
    AlmondTextura(const std::string& nombre);
    void cargarFichero (const std::string& nombre) override; 
    unsigned int getId();
    int getWidth();
    int getHeight();

    unsigned int id; //(glGenTextures)
    int width;
    int height;
    int nrChannels; //number of color channels

private:

    
};

#endif 