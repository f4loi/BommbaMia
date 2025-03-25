#ifndef ALMONDSHADER_H
#define ALMONDSHADER_H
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

enum AlmondShaderType{
    VERTEX,
    FRAGMENT
};

class AlmondShader : public AlmondRecurso
{
public:
    AlmondShader();
    ~AlmondShader();
    //constructor predefinido
    AlmondShader(const std::string& nombre);
    void cargarFichero (const std::string& nombre) override; 

    AlmondShaderType tipo;
    GLuint shaderProgram; // Programa de shaders // ID del programa de shaders

    void usar();
    void cargarShadersDesdeArchivo(const std::string& rutaArchivo, std::string& stringShaderCode);
    GLuint compilarShaders(const std::string& shaderCode, AlmondShaderType tipo); 
    GLuint compilarShader(const std::string& codigoFuente, GLenum tipoShader);
    //MENSAJE PARA JUAN CREA UN GET DEl GLuint del shader, NO es el shaderprogram, es el que se crea en compilarShader-----------------------------------------------------------------------
    GLuint getShader();
    // GLuint compilarShader(GLenum tipo, const std::string& codigo);
    // std::string leerArchivo(const std::string& ruta);



    // Métodos para asignar valor a uniforms
    // setInt
    // setFloat
    // setMat4 ...

    //variables
    //int id (glCreateProgram)

    

private:

    
};

#endif 