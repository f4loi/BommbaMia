#ifndef ALMONDGESTORRECURSOS_H
#define ALMONDGESTORRECURSOS_H

#include <vector>
#include <iostream>
#include <string> 
#include <unordered_map>
#include <memory>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

#include "AlmondRecurso.h"
#include "AlmondMalla.h" 
#include "AlmondTextura.h" 
#include "AlmondMaterial.h"
#include "AlmondShader.h"

class AlmondGestorRecursos {
    public:
        AlmondGestorRecursos();
        ~AlmondGestorRecursos();

        //plantilla para que reconozca diferentes tipos de recursos
        template <typename T>
        T* getRecurso(const std::string& nombre) {
            // Buscar si el recurso ya está almacenado
            auto it = recursos.find(nombre);
            if (it != recursos.end()) {
                //std::cout << "Recurso encontrado en caché: " << nombre << std::endl;
                return dynamic_cast<T*>(it->second.get()); 
            }

            std::cout << "Cargando nuevo recurso: " << nombre << std::endl;

            // Crear el recurso según la extensión
            std::unique_ptr<AlmondRecurso> nuevoRecurso;
            if (nombre.ends_with(".obj") || nombre.ends_with(".fbx")) {
                nuevoRecurso = std::make_unique<AlmondMalla>(nombre, this);
            }else if(nombre.ends_with(".jpg") || nombre.ends_with(".png") || nombre.ends_with(".bmp")){ //formatos que admite texturas:(.jpg, .jpeg)(.png)(.bmp)(.gif)(.psd)(.tga)(.hdr)(.pic)(.ppm, .pgm)
                nuevoRecurso = std::make_unique<AlmondTextura>(nombre);
            }else if(nombre.ends_with(".AlmondVertex") || nombre.ends_with(".AlmondFragment")){ //formatos que admite shaders:(.AlmondShader es creado por nosotros, este tipo no existe en realidad)
                nuevoRecurso = std::make_unique<AlmondShader>(nombre);
            }else if(nombre.ends_with(".mtl")){ //formatos que admite materiales:(.mtl)
                nuevoRecurso = std::make_unique<AlmondMaterial>(nombre);
            } else {
                std::cerr << "Error: Tipo de recurso desconocido para " << nombre << std::endl;
                return nullptr;
            }

            // Cargar el recurso
            nuevoRecurso->cargarFichero(nombre);

            // Guardarlo en la caché
            T* ptrRecurso = dynamic_cast<T*>(nuevoRecurso.get());  
            recursos[nombre] = std::move(nuevoRecurso);

            return ptrRecurso;
        }


        //variables
        std::unordered_map<std::string, std::unique_ptr<AlmondRecurso>> recursos;  


        AlmondMaterial* getMaterial(const std::string& nombre, glm::vec3 ambient,glm::vec3 diffuse,glm::vec3 specular, float shininess, const std::string& textura); // esta es especial y se usa para cargarlos directamente desde la malla con assimp

        private:

            
    };

#endif