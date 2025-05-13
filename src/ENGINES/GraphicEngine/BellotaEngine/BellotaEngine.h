#ifndef BELLOTAENGINE_H
#define BELLOTAENGINE_H
#include <vector>
#include <iostream>
#include <string>
#include <memory>
#include "AlmondNode.h"
#include "AlmondEntidad.h"
#include "AlmondEntidadLuz.h"
#include "AlmondEntidadCamara.h"
#include "AlmondEntidadModelo.h"
#include "AlmondEntidadAnimacion.h"
#include "AlmondGestorRecursos.h"
#include "../../../utils/miVector2.h"
#include "AlmondParticula.h"

//LIBRERIAS DE OPENGL
#include <GL/glew.h>
#include <GLFW/glfw3.h> // Will drag system OpenGL headers


class BellotaEngine {
public:

    //funciones clasicas
    BellotaEngine();
    ~BellotaEngine();
    BellotaEngine(int const w, int const h, const std::string &n);
    void inicializarMotor(int const w, int const h, const std::string &n);
    void finalizarMotor();
    bool motorEnFuncionamiento();
    void actualizarPantalla();
    void configurarOpenGL();
    void limpiarPantalla(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    GLFWwindow* getWindow();
    void dibujarRectanguloConColor(float x, float y, float width, float height, float r, float g, float b, float a);//dibuja un rectangulo de la forma mas basica
    void PintarSpriteTextura(const std::string &nombre, float x, float y, float escala, float rotacion,float r, float g, float b, float a);
    void CrearArbolDeJuego();
    void CargarMapa(float x, float y, float z, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
    void RecorrerArbolDeJuego();
    void CrearCamara(glm::vec3 targetn, glm::vec3 upn, float fov, bool pers, glm::vec3 campos);
    double getTiempoAcumulado();
    void CargarPersonajes(float x, float y, float z, const std::string &nombre);
    void CargarPersonajesRotacion(float x, float y, float z, const std::string &nombre, float rota);
    void SetTargetFPS(int fps); // Función para establecer el FPS objetivo
    int GetFPS();
    void ModificarCamara(glm::vec3 targetn, glm::vec3 upn, float fov, bool pers, glm::vec3 campos);
    void DibujarCubos(float x, float y, float z, double width, double height, double length, float r, float g, float b, float a);
    void CargarDecoraciones(float x, float y, float z, const std::string &nombre, float rota, int zona);
    MiVector2 getWH(const std::string &nombre);
    void DibujarTextosPropios(std::string texto, int x, int y);
    void CargarPW(float x, float y, float z,float rota, const std::string &nombre);
    void PrecargarRecursosMalla(const std::string &nombre);
    void SetVSync(bool enabled);
    bool IsVSyncActivo() const;
    //void GuardarInicioDeFrame();
    AlmondNode* CargarPersonajesYDevuelve(float x, float y, float z, const std::string &nombre);
    void EliminarPersonaje(AlmondNode* aborrar);
    void Reset();
    void CargarPintura(float x, float y, float z, const std::string &nombre);
    AlmondNode* CargarBombasYDevuelve(float x, float y, float z, const std::string &nombre);
    void AnyadirBombaRastro(AlmondNode* padreBomba, float x, float y, float z, const std::string &nombre);
    //funciones para frames
    void GuardarInicioDeFrame();
    void CrearLuz(int tipoLuz,glm::vec3 posicion,glm::vec3 direccion,glm::vec3 color,float ambStrength,float diffStrength,float specStrength,
        float atenCte,float atenLineal,float atenCuadrat,float apertura,float penumbra);

    void setTilesActivos(bool);
    AlmondNode* CrearLuzFocoPlayer(int tipoLuz,glm::vec3 posicion,glm::vec3 direccion,glm::vec3 color,float ambStrength,float diffStrength,float specStrength,
        float atenCte,float atenLineal,float atenCuadrat,float apertura,float penumbra);

    void pintarParticula(AlmondParticula& pasada);

    //----------------------------------animaciones---------------------------------
    AlmondNode* CargarAnimacionesYDevuelve(float x, float y, float z,const std::string &nombreAnimacion, const std::vector<std::string> &rutasAnimacion);
    //----------------------------------animaciones---------------------------------

    //variables
    GLFWwindow* window; //puntero a la ventana que sera la que muestre el juego
    //creo el gestor de recursos
    AlmondGestorRecursos gestor;  // Crear el gestor de recursos
    std::vector<std::unique_ptr<AlmondNode>> nodosJuego;    //arbol del juego
    std::vector<AlmondNode*> camaras;
    std::vector<AlmondNode*> luces;

    //para los fotogramas
    double tiempoPorFrame = 1.0 / 60.0; // se actualiza con SetTargetFPS
    double tiempoDeInicio = 0.0;        // marca el inicio del frame
    double deltaTime = 0.0;             // duración del frame actual
    double fpsActual = 0.0;             // FPS calculado real
    double acumulador = 0.0;      // tiempo acumulado desde el último update
    double tiempoAnterior = 0.0;  // tiempo del frame anterior
    double fpsReal = 0.0; // FPS real


private:

bool vsyncActivo = false;
bool tilesActivos = false;
    
};

#endif