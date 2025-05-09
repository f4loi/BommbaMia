#ifndef ALMONDPARTICULA_H
#define ALMONDPARTICULA_H

#include "AlmondShader.h"
#include "AlmondTextura.h"

#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

//para cargar materiales podemos hacer un archivo .json, guardar los valores y el nombre para el material(cargariamos todo al inicio) y luego asignar esos materiales a los modelos que queramos
class AlmondParticula
{
public:
    AlmondParticula();
    //constructor propio
    AlmondParticula(glm::vec3 posi,glm::vec3 col,float tam, float vida, glm::vec3 velo, glm::vec3 verti[4],AlmondShader* shaderVertexPAS,AlmondShader* shaderFragmentPAS,float ang, AlmondTextura* tex, int tip);
    ~AlmondParticula();
    //---------------------------GETTERS----------------------
    glm::vec3 getPosicion() const;
    glm::vec3 getColor() const;
    float getTamanyo() const;
    float getVida() const;
    glm::vec3 getVelocidad() const;
    const glm::vec3* getVertices() const; // Getter para vertices
    int getTipoDeParticula();
    //---------------------------SETTERS----------------------
    void setPosicion(glm::vec3 posi);
    void setColor(glm::vec3 col);
    void setTamanyo(float tam);
    void setVida(float vid);
    void setVelocidad(glm::vec3 vel);
    void setVertices(const glm::vec3 verts[4]); // Setter para vertices
    void setTipoDeParticula(int tip);
    //----------------------FUNCIONES PROPIAS----------------
    void configurar();
    void dibujar(const glm::mat4& view, const glm::mat4& projection,const glm::vec3& campos);
    void actualizarParticulas(float dt);
    void actualizarHumo(float dt);
    void actualizarExplosion(float dt);
    void actualizarChispa(float dt);

    void setAngulo(float a);
    float getAngulo() const;
    void setTextura(AlmondTextura* tex);
    AlmondTextura* getTextura() const;

private:
    glm::vec3 posicion;
    glm::vec3 color;
    float tamanyo;
    float vida; // <= 0: muerta
    glm::vec3 velocidad;
    glm::vec3 vertices[4]; // usando GLM //tendra 4
    float vidaInicial; 
    float angulo;
    int tipoDeParticula;

    unsigned int VAO, VBO, EBO, VBOinstancia;
    GLuint shaderProgram; // Programa de shaders
    AlmondShader* shaderVertex; 
    AlmondShader* shaderFragment;
    AlmondTextura* textura;
    
};

#endif 