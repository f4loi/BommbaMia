#include "AlmondParticula.h"

AlmondParticula::AlmondParticula(){
    shaderVertex = nullptr;
    shaderFragment = nullptr;
    VAO = 0;
    VBO = 0;
    EBO = 0;
    setPosicion(glm::vec3(0.0f, 0.0f, 0.0f));
    setColor(glm::vec3(0.0f, 0.0f, 0.0f));
    setTamanyo(0.0f);
    setVida(0.0f);
    setVelocidad(glm::vec3(0.0f, 0.0f, 0.0f));
    glm::vec3 verti[4] = {
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3( 0.0f, 0.0f, 0.0f),
        glm::vec3( 0.0f,  0.0f, 0.0f),
        glm::vec3(0.0f,  0.0f, 0.0f)
    };
    setVertices(verti);
    configurar();
}

AlmondParticula::AlmondParticula(glm::vec3 posi,glm::vec3 col,float tam, float vida, glm::vec3 velo, glm::vec3 verti[4], AlmondShader* shaderVertexPAS,AlmondShader* shaderFragmentPAS){
    shaderVertex = nullptr;
    shaderFragment = nullptr;
    VAO = 0;
    VBO = 0;
    EBO = 0;
    shaderVertex = shaderVertexPAS;
    shaderFragment = shaderFragmentPAS;
    setPosicion(posi);
    setColor(col);
    setTamanyo(tam);
    setVida(vida);
    setVelocidad(velo);
    setVertices(verti);
    configurar();
}

AlmondParticula::~AlmondParticula(){

}

//---------------------------GETTERS----------------------
glm::vec3 AlmondParticula::getPosicion(){
    return posicion;
}
glm::vec3 AlmondParticula::getColor(){
    return color;
}
float AlmondParticula::getTamanyo(){
    return tamanyo;
}
float AlmondParticula::getVida(){
    return vida;
}
glm::vec3 AlmondParticula::getVelocidad(){
    return velocidad;
}
const glm::vec3* AlmondParticula::getVertices() const { 
    return vertices; 
}
//---------------------------SETTERS----------------------
void AlmondParticula::setPosicion(glm::vec3 posi){
    posicion = posi;
}
void AlmondParticula::setColor(glm::vec3 col){
    color = col;
}
void AlmondParticula::setTamanyo(float tam){
tamanyo = tam;
}
void AlmondParticula::setVida(float vid){
    vida = vid;
}
void AlmondParticula::setVelocidad(glm::vec3 vel){
    velocidad = vel;
}
void AlmondParticula::setVertices(const glm::vec3 verts[4])
{
    for (int i = 0; i < 4; ++i)
    {
        vertices[i] = verts[i];
    }
}
 //----------------------FUNCIONES PROPIAS----------------
 void AlmondParticula::configurar() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO); // NUEVO: crear EBO

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Reservar espacio para quad + datos de instancia
    std::size_t quadSize = sizeof(vertices);
    std::size_t datosInstanciaSize = sizeof(posicion) + sizeof(color) + sizeof(tamanyo);
    glBufferData(GL_ARRAY_BUFFER, quadSize + datosInstanciaSize, nullptr, GL_DYNAMIC_DRAW);

    // Subir primero los vértices del quad
    glBufferSubData(GL_ARRAY_BUFFER, 0, quadSize, vertices);

    // Subir los datos iniciales de instancia (pos, color, tamanyo)
    std::size_t offset = quadSize;
    glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(posicion), glm::value_ptr(posicion));
    offset += sizeof(posicion);
    glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(color), glm::value_ptr(color));
    offset += sizeof(color);
    glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(tamanyo), &tamanyo);

    // Configurar atributos
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

    std::size_t instanceDataStart = quadSize;

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)(instanceDataStart));
    glVertexAttribDivisor(1, 1);

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)(instanceDataStart + sizeof(glm::vec3)));
    glVertexAttribDivisor(2, 1);

    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(float), (void*)(instanceDataStart + sizeof(glm::vec3) + sizeof(glm::vec3)));
    glVertexAttribDivisor(3, 1);

    // --- NUEVO: Subir índices del quad ---
    unsigned int indices[] = {
        0, 1, 2,  // primer triángulo
        2, 3, 0   // segundo triángulo
    };

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glBindVertexArray(0); // Limpiar

    // Crear programa de shaders
    if(shaderVertex != nullptr && shaderFragment != nullptr){
        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, shaderVertex->getShader());
        glAttachShader(shaderProgram, shaderFragment->getShader());
        glLinkProgram(shaderProgram);

        GLint success;
        GLchar infoLog[512];
        glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
            std::cerr << "Error linkeando el Shader Program: " << infoLog << std::endl;
        }
    }
}

void AlmondParticula::dibujar(const glm::mat4& view, const glm::mat4& projection,const glm::vec3& campos){
    glUseProgram(shaderProgram);//aqui ira la funcion de usar del shader
             
    //se coge la direccion donde se enviaran
    GLint viewLoc  = glGetUniformLocation(shaderProgram, "view");
    GLint projLoc  = glGetUniformLocation(shaderProgram, "projection");
    GLint viewPosLoc  = glGetUniformLocation(shaderProgram, "viewPos");

    //se envian los datos de los uniforms
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);
    glUniform3fv(viewPosLoc, 1, glm::value_ptr(campos));

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // actualizar posición
    std::size_t offset = sizeof(vertices);
    glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(posicion), glm::value_ptr(posicion));
    offset += sizeof(posicion);

    // actualizar color
    glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(color), glm::value_ptr(color));
    offset += sizeof(color);

    // actualizar tamaño
    glBufferSubData(GL_ARRAY_BUFFER, offset, sizeof(tamanyo), &tamanyo);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    //dibujamos
    glBindVertexArray(VAO);
    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, 1); // solo 1 instancia aquí
    glBindVertexArray(0);
}