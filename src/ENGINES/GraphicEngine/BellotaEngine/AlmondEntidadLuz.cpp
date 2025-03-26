#include "AlmondEntidadLuz.h"


    AlmondEntidadLuz::AlmondEntidadLuz(){
        shaderFiguraVertex = nullptr;
        shaderLuzYFigura = nullptr; 
        shaderFigura = nullptr;
        inicializarCuboLuz();
    }
    AlmondEntidadLuz::~AlmondEntidadLuz(){

    }
    void AlmondEntidadLuz::dibujar(const glm::mat4& transformacion, const glm::mat4& view, const glm::mat4& projection, const glm::vec3& campos){
        //dibujara el cubo
        // Usar el programa de shaders del cubo de luz
    glUseProgram(shaderProgramCUBO);

        GLuint modelLoc = glGetUniformLocation(shaderProgramCUBO, "model");
        GLuint viewLoc = glGetUniformLocation(shaderProgramCUBO, "view");
        GLuint projLoc = glGetUniformLocation(shaderProgramCUBO, "projection");

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(transformacion));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        // Vincular el VAO del cubo de luz y dibujarlo
        glBindVertexArray(lightVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);

    }
    void AlmondEntidadLuz::setIntensidad (glm::vec4 inten){
        intensidad = inten;
    }
    glm::vec4 AlmondEntidadLuz::getIntensidad (){
        return intensidad;
    }
    void AlmondEntidadLuz::cargarShadersLuz(AlmondShader* SFV, AlmondShader* SLYF, AlmondShader* SF){
        shaderFiguraVertex = SFV;
        shaderLuzYFigura = SLYF; 
        shaderFigura = SF;
    }

//esta funcion es solamente para pintar un cubo que servira de referencia como si fuera la luz
    void AlmondEntidadLuz::inicializarCuboLuz() {
        float vertices[] = {
            // Cara trasera
            -0.1f, -0.1f, -0.1f,  0.1f, -0.1f, -0.1f,  0.1f,  0.1f, -0.1f,
            0.1f,  0.1f, -0.1f, -0.1f,  0.1f, -0.1f, -0.1f, -0.1f, -0.1f,

            // Cara delantera
            -0.1f, -0.1f,  0.1f,  0.1f, -0.1f,  0.1f,  0.1f,  0.1f,  0.1f,
            0.1f,  0.1f,  0.1f, -0.1f,  0.1f,  0.1f, -0.1f, -0.1f,  0.1f,

            // Cara izquierda
            -0.1f, -0.1f, -0.1f, -0.1f,  0.1f, -0.1f, -0.1f,  0.1f,  0.1f,
            -0.1f,  0.1f,  0.1f, -0.1f, -0.1f,  0.1f, -0.1f, -0.1f, -0.1f,

            // Cara derecha
            0.1f, -0.1f, -0.1f,  0.1f,  0.1f, -0.1f,  0.1f,  0.1f,  0.1f,
            0.1f,  0.1f,  0.1f,  0.1f, -0.1f,  0.1f,  0.1f, -0.1f, -0.1f,

            // Cara inferior
            -0.1f, -0.1f, -0.1f,  0.1f, -0.1f, -0.1f,  0.1f, -0.1f,  0.1f,
            0.1f, -0.1f,  0.1f, -0.1f, -0.1f,  0.1f, -0.1f, -0.1f, -0.1f,

            // Cara superior
            -0.1f,  0.1f, -0.1f,  0.1f,  0.1f, -0.1f,  0.1f,  0.1f,  0.1f,
            0.1f,  0.1f,  0.1f, -0.1f,  0.1f,  0.1f, -0.1f,  0.1f, -0.1f
        };

        //guarda los vertices
        glGenVertexArrays(1, &lightVAO);
        glGenBuffers(1, &lightVBO);
        
        glBindVertexArray(lightVAO);
        
        glBindBuffer(GL_ARRAY_BUFFER, lightVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        posicion.x = 1.2f;
        posicion.y = 1.0f;
        posicion.z = 2.0f;
    }

    void AlmondEntidadLuz::crearPrograma(){
        //compruebo que estan los shaders y creo los programas en este caso dos uno para la luz y otro para el cubo que representa la luz
        if(shaderFiguraVertex != nullptr && shaderLuzYFigura != nullptr){
            //recibir el gluint de los shaders para crear el programa
            shaderProgram = glCreateProgram();
            glAttachShader(shaderProgram, shaderFiguraVertex->getShader());
            glAttachShader(shaderProgram, shaderLuzYFigura->getShader());
            glLinkProgram(shaderProgram);

            GLint success;
            GLchar infoLog[512];

            glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
                std::cerr << "Error linkeando el Shader Program: " << infoLog << std::endl;
            }
        }
        if(shaderFigura != nullptr && shaderFiguraVertex != nullptr){
            //recibir el gluint de los shaders para crear el programa
            shaderProgramCUBO = glCreateProgram();
            glAttachShader(shaderProgramCUBO, shaderFiguraVertex->getShader());
            glAttachShader(shaderProgramCUBO, shaderFigura->getShader());
            glLinkProgram(shaderProgramCUBO);

            GLint success;
            GLchar infoLog[512];

            glGetProgramiv(shaderProgramCUBO, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(shaderProgramCUBO, 512, NULL, infoLog);
                std::cerr << "Error linkeando el Shader Program: " << infoLog << std::endl;
            }
        }
    }