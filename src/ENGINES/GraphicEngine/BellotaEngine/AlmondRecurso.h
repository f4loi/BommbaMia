#ifndef ALMONDRECURSO_H
#define ALMONDRECURSO_H

#include <string>
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>

class AlmondRecurso {
public:
    
    virtual ~AlmondRecurso() = default;

    // Métodos virtuales
    virtual void cargarFichero(const std::string& nombre) = 0; // Método puro a implementar

    // Getters y Setters para el nombre del recurso
    std::string getNombre() const { return nombre; }
    void setNombre(const std::string& nuevoNombre) { nombre = nuevoNombre; }

private:

protected: // Para que las subclases puedan acceder a estas cosas, si queremos que sean globales
    std::string nombre; // Nombre del recurso (textura, modelo, etc.)
    
};

#endif