#ifndef ALMONDMALLA_H
#define ALMONDMALLA_H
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
#include "AlmondMaterial.h"
#include "AlmondShader.h"

//librerias assimp
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <unordered_map>
class AlmondGestorRecursos;
//class AlmondNode;
#include "AlmondNode.h"
// #include "AlmondEntidad.h"
// #include "AlmondEntidadLuz.h"


//estructura de los vertices 
struct AlmondVertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
};

struct SubMalla {
    std::vector<AlmondVertex> vertices;
    std::vector<unsigned int> indices;
    unsigned int VAO, VBO, EBO;
    unsigned int materialIndex;
    GLuint shaderProgram; // Programa de shaders
    AlmondShader* shaderVertex; 
    AlmondShader* shaderFragment;

    // Cache de ubicaciones de uniformes
    GLint modelLoc = -1;
    GLint viewLoc = -1;
    GLint projLoc = -1;
    GLint viewPosLoc = -1;
    GLint texLoc = -1;
    GLint objectColorLoc = -1;
    GLint ambLoc = -1;
    GLint difLoc = -1;
    GLint speLoc = -1;
    GLint shiLoc = -1;
    //GLint u_numLightsLoc = -1;

    SubMalla() : VAO(0), VBO(0), EBO(0), materialIndex(0) {}

    //funcion que carga esto y evita hacerlo todo el rato
    void cacheUniformLocations() {
        modelLoc        = glGetUniformLocation(shaderProgram, "model");
        viewLoc         = glGetUniformLocation(shaderProgram, "view");
        projLoc         = glGetUniformLocation(shaderProgram, "projection");
        viewPosLoc      = glGetUniformLocation(shaderProgram, "viewPos");
        texLoc          = glGetUniformLocation(shaderProgram, "texture1");
        objectColorLoc  = glGetUniformLocation(shaderProgram, "objectColor");
        ambLoc          = glGetUniformLocation(shaderProgram, "amb");
        difLoc          = glGetUniformLocation(shaderProgram, "dif");
        speLoc          = glGetUniformLocation(shaderProgram, "spe");
        shiLoc          = glGetUniformLocation(shaderProgram, "shi");
        //u_numLightsLoc    = glGetUniformLocation(shaderProgram, "numLights");
    }

    void cargarShaders(AlmondShader* shaderVertexPAS,AlmondShader* shaderFragmentPAS){
        shaderVertex = shaderVertexPAS;
        shaderFragment = shaderFragmentPAS;
    }

    void setupMesh() {
        // Crear el programa de shaders
        shaderProgram = glCreateProgram();
        // const std::string& ruta = "Recursos/shaderPrue.AlmondVertex";
        // const std::string& ruta2 = "Recursos/shaderPrue.AlmondFragment";
        glAttachShader(shaderProgram, shaderVertex->getShader());
        glAttachShader(shaderProgram, shaderFragment->getShader());
        glLinkProgram(shaderProgram);

        GLint success;
        GLchar infoLog[512];

        glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
           // std::cerr << "Error linkeando el Shader Program: " << infoLog << std::endl;
        }
    // ----- CREAR Y COMPILAR SHADERS ----- SON DE PRUEBA, ESTE CODIGO SE BORRARA

        // Genera los identificadores para el VAO, VBO y EBO
        glGenVertexArrays(1, &VAO); // Almacena la configuración de los atributos de los vértices.
        glGenBuffers(1, &VBO); // Almacena la información de los vértices (posiciones, normales, coordenadas de textura, etc.).
        glGenBuffers(1, &EBO); // Almacena los índices de los vértices para dibujar elementos con glDrawElements.

        // std::cerr << "VAO: " << VAO << ", VBO: " << VBO << ", EBO: " << EBO << std::endl;

        // Vincula el VAO (esto comienza el proceso de configuración)
        glBindVertexArray(VAO);

        // Vincula el VBO (almacena los datos de los vértices)
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(AlmondVertex), &vertices[0], GL_STATIC_DRAW);  // Sube los datos de los vértices a la GPU

        // Vincula el EBO (almacena los índices)
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

        // Especifica la estructura de los vértices:
        // 1. Posiciones de los vértices
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(AlmondVertex), (void*)0);

        // 2. Normales de los vértices
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(AlmondVertex), (void*)offsetof(AlmondVertex, Normal));

        // 3. Coordenadas de textura
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(AlmondVertex), (void*)offsetof(AlmondVertex, TexCoords));

        // Desvincula el VAO (para terminar la configuración)
        glBindVertexArray(0);

        cacheUniformLocations();

    }

    void draw(const glm::mat4& transformacion, const glm::mat4& view, const glm::mat4& projection, const std::vector<AlmondMaterial*>& materiales, const std::vector<int>& materialesIndex, const glm::vec3& campos, std::vector<AlmondNode*> luces) const{
        //std::cout << "Material Index: " << materialIndex << std::endl; // Esto funciona
            glUseProgram(shaderProgram);//aqui ira la funcion de usar del shader
             
            // GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
            // GLint viewLoc  = glGetUniformLocation(shaderProgram, "view");
            // GLint projLoc  = glGetUniformLocation(shaderProgram, "projection");
            // GLint viewPosLoc  = glGetUniformLocation(shaderProgram, "viewPos");
            // GLint texLoc   = glGetUniformLocation(shaderProgram, "texture1");  // Ubicación de la textura en el shader

            // glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &model[0][0]);
            // glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
            // glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &transformacion[0][0]);
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
            glUniform3fv(viewPosLoc, 1, glm::value_ptr(campos));

             // --- NUEVO: Pasar los uniformes de la luz ---    ESTO HAY QUE PASARSELO LUEGO DESDE LA LUZ COMO SEA(PENSARLO)
            // glm::vec3 lightPos(12.0f, 20.0f, 25.0f);  // Posición de la luz
            // glm::vec3 lightColor(1.0f, 1.0f, 1.0f); // Luz blanca
            glm::vec3 objectColor(1.0f, 0.0f, 0.0f); // Objeto rojo
            glm::vec3 amb(0.0f, 0.0f, 0.0f); // ambiente
            glm::vec3 dif(0.0f, 0.0f, 0.0f); // Objeto rojo
            glm::vec3 spe(0.0f, 0.0f, 0.0f); // Objeto rojo
            float shi = 0.0f;

            unsigned int textureIndex = 0;
            //cojo el color del material
            // Buscar la posición correcta en materialesIndex
            auto it = std::find(materialesIndex.begin(), materialesIndex.end(), materialIndex);

            if (it != materialesIndex.end()) {
                size_t pos = std::distance(materialesIndex.begin(), it); // Obtener la posición en el vector

                if (pos < materiales.size() && materiales[pos] != nullptr) {
                    objectColor = materiales[pos]->getColor(); // Obtener el color correcto
                    //obtengo los variasbles para las luces del material
                    amb = materiales[pos]->getAmbient();
                    dif = materiales[pos]->getDiffuse();
                    spe = materiales[pos]->getSpecular();
                    shi = materiales[pos]->getShininess();
                    // std::cout << "MaterialIndex: " << materialIndex << " Color: "
                    //         << objectColor.r << ", " << objectColor.g << ", " << objectColor.b << std::endl;
                    //obtengo la textura
                    AlmondTextura* aux = materiales[pos]->getTextura();
                    if(aux != nullptr){
                        textureIndex = aux->getId();
                    }
                } else {
                   // std::cerr << "Error: Índice fuera de rango en materiales." << std::endl;
                }
            } else {
               // std::cerr << "MaterialIndex no encontrado en materialesIndex: " << materialIndex << std::endl;
            }

            // GLint lightPosLoc  = glGetUniformLocation(shaderProgram, "lightPos");
            // GLint lightColorLoc = glGetUniformLocation(shaderProgram, "lightColor");
            // GLint objectColorLoc = glGetUniformLocation(shaderProgram, "objectColor");
            // GLint ambLoc = glGetUniformLocation(shaderProgram, "amb");
            // GLint difLoc = glGetUniformLocation(shaderProgram, "dif");
            // GLint speLoc = glGetUniformLocation(shaderProgram, "spe");
            // GLint shiLoc = glGetUniformLocation(shaderProgram, "shi");

            // glUniform3fv(lightPosLoc, 1, glm::value_ptr(lightPos));
            // glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));
            glUniform3fv(objectColorLoc, 1, glm::value_ptr(objectColor));
            glUniform3fv(ambLoc, 1, glm::value_ptr(amb));
            glUniform3fv(difLoc, 1, glm::value_ptr(dif));
            glUniform3fv(speLoc, 1, glm::value_ptr(spe));
            glUniform1f(shiLoc, shi);  // Correcto para un float
            //---------------------------------------LUCES-----------------------------------------------------
            const int MAX_LIGHTS = 16;
            int numLights = std::min(static_cast<int>(luces.size()), MAX_LIGHTS);
            glUniform1i(glGetUniformLocation(shaderProgram, "numLights"), numLights);

            for (int i = 0; i < numLights; ++i) {
                AlmondNode* nodoLuz = luces[i];
                auto entidad = nodoLuz->getEntidad();

                auto* luz = dynamic_cast<AlmondEntidadLuz*>(entidad); // aseguramos que es luz
                if (luz == nullptr) {
                    //std::cerr << "Advertencia: Nodo no contiene una luz válida\n";
                    continue;
                }

                std::string base = "lights[" + std::to_string(i) + "].";

                glUniform3fv(glGetUniformLocation(shaderProgram, (base + "intensidad").c_str()), 1, glm::value_ptr(luz->getIntensidad()));
                glUniform3fv(glGetUniformLocation(shaderProgram, (base + "posicion").c_str()), 1, glm::value_ptr(luz->getPosicion()));
                glUniform3fv(glGetUniformLocation(shaderProgram, (base + "direccion").c_str()), 1, glm::value_ptr(luz->getDireccion()));

                glUniform1f(glGetUniformLocation(shaderProgram, (base + "ambientStrength").c_str()), luz->getAmbientStrength());
                glUniform1f(glGetUniformLocation(shaderProgram, (base + "diffuseStrength").c_str()), luz->getDiffuseStrength());
                glUniform1f(glGetUniformLocation(shaderProgram, (base + "specularStrength").c_str()), luz->getSpecularStrength());

                glUniform1f(glGetUniformLocation(shaderProgram, (base + "atenCte").c_str()), luz->getAtenCte());
                glUniform1f(glGetUniformLocation(shaderProgram, (base + "atenLineal").c_str()), luz->getAtenLineal());
                glUniform1f(glGetUniformLocation(shaderProgram, (base + "atenCuadrat").c_str()), luz->getAtenCuadrat());

                glUniform1f(glGetUniformLocation(shaderProgram, (base + "apertura").c_str()), luz->getApertura());
                glUniform1f(glGetUniformLocation(shaderProgram, (base + "penumbra").c_str()), luz->getPenumbra());

                glUniform1i(glGetUniformLocation(shaderProgram, (base + "tipoLuz").c_str()), luz->getTipoLuz());
            }
            // --- AHORA ENLAZAMOS LA TEXTURA ---
            if (textureIndex != 0) {  // Verifica que la textura es válida
                glUniform1i(glGetUniformLocation(shaderProgram, "hasTexture"), 1);
                glActiveTexture(GL_TEXTURE0);  // Activa la unidad de textura 0
                glBindTexture(GL_TEXTURE_2D, textureIndex);  // Vincula la textura
                //glUniform1i(texLoc, 0);  // Asigna la textura a la unidad 0 en el shader
            } else {
               // std::cerr << "Advertencia: No se encontró una textura válida. Se usará una textura vacía." << std::endl;
                glUniform1i(glGetUniformLocation(shaderProgram, "hasTexture"), 0);
                glBindTexture(GL_TEXTURE_2D, 0);  // Usa una textura vacía si no hay una válida
            }

            // Asigna la textura al shader
           glUniform1i(texLoc, 0);  // Indica que la textura está en la unidad 0

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(indices.size()), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
};


class AlmondMalla : public AlmondRecurso
{
public:
    AlmondMalla();
    ~AlmondMalla();
    //constructor predefinido
    AlmondMalla(const std::string& nombre);
    AlmondMalla(const std::string& nombre,AlmondGestorRecursos* gestor);
    void dibujar(const glm::mat4&, const glm::mat4&, const glm::mat4&, const glm::vec3&, std::vector<AlmondNode*> );
    void cargarFichero (const std::string& nombre) override; 
    void cargarTexturaALaMalla(AlmondTextura* tex);

    void cargarGestor(AlmondGestorRecursos* gestor);
    void cargarAlmondVertexShader();
    void cargarAlmondFragmentShader();
    void PasarShadersASubmallas();
    AlmondGestorRecursos* gestorGuardado;

    std::vector<SubMalla> subMallas;
    std::vector<AlmondTextura*> texturas; // seran de la clase AlmondTextura y sera un vector de punteros obtenidos con el get del gestor de recursos
    //tendremos materiales y los materiales estan compuestos por las texturas(y mas cosas pero puede que solo sea una textura)
    //almacenar los material index que indican a la malla que material usa cada malla
    std::vector<AlmondMaterial*> materiales;
    std::vector<int> materialesIndex;
    //shaders
    AlmondShader* shaderVertex; 
    AlmondShader* shaderFragment;

    //getters bounding box
    glm::vec3 getCentroBoundingBox() const;
    float getTamanyoBoundingBox() const;
    glm::vec3 getMinVertex() const;
    glm::vec3 getMaxVertex() const;
    
private:
    
    void procesarNodo(aiNode* nodo, const aiScene* scene);
    void procesarMalla(aiMesh* mesh, const aiScene* scene);

    glm::vec3 centroBoundingBox;
    float tamanyoBoundingBox;  // Lado del cubo, //coge el tamaño de la cara mas grande, para que no quede nada fuera del bounding box
    glm::vec3 minVertex;
    glm::vec3 maxVertex;
    
    
};

#endif 