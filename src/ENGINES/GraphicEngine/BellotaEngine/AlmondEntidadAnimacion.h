#ifndef ALMONDENTIDADANIMACION_H
#define ALMONDENTIDADANIMACION_H
//#include "AlmondEntidadModelo.h"
#include "AlmondEntidad.h"
#include "AlmondGestorRecursos.h"
#include "AlmondTextura.h"
#include <vector>
//includes de librerias de glm y glmatrix
#include <glm/glm.hpp>  
#include <glm/gtc/matrix_transform.hpp>  
#include <glm/gtc/type_ptr.hpp>
#include <unordered_map>
#include <string>

class AlmondNode;

class AlmondEntidadAnimacion : public AlmondEntidad {
public:
    AlmondEntidadAnimacion();
    ~AlmondEntidadAnimacion();

    void dibujar(const glm::mat4&, const glm::mat4&, const glm::mat4&, const glm::vec3&, std::vector<AlmondNode*>) override;
    void actualizarAnimacion(float deltaTime);

    void guardarGestor(AlmondGestorRecursos* gestor);
    bool getCargado();

    void cargarAnimacion(const std::string& nombreAnim, const std::vector<std::string>& rutasFrames);
    void reproducirAnimacion(const std::string& nombreAnim);

    void setFPS(float fps);
    void setLoop(bool loop);

private:
    std::unordered_map<std::string, std::vector<AlmondMalla*>> animaciones;
    std::string animacionActual;

    float tiempoAcumulado;
    int frameActual;
    float fps;
    bool loop;
    bool cargado;

    AlmondGestorRecursos* gestorGuardado;
};

#endif