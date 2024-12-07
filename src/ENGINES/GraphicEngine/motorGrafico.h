#ifndef MOTORRAYLIB_H
#define MOTORRAYLIB_H

#include "raylib.h"
#include <stdexcept>
//#include <iostream>
//#include <memory>
//#include <cstdint>
#include <string>
#include "../ECS/EntityManager.h"

struct Entity;

struct ElMotorRaylib {
    // Constructor
    ElMotorRaylib(int const w, int const h, const std::string& n);

    // Destructor
    ~ElMotorRaylib();

    // Funciones del motor
    bool run();
    void closeMotor();
    void empezarEscena();
    void acabarEscena();
    void dibujaEntidad(EntityManager &em, Entity const& e);
    void dibujaMapa();
    void dibujaHud();
    void gameRender(EntityManager &em);
    void menuRender();
    void iniciarMotor();
    void configurarCamara();
    void DibujarCubo(Vector3 , double , double , double , Color );
    void DibujarAlambresCubo(Vector3 , double , double , double , Color );
    void DibujarEsfera(Vector3 , double , Color );
    void DibujarPlanos(Vector3 , Vector2 , Color );
    void DibujarTriangulos(Vector2 , Vector2 ,Vector2 , Color );
    void DibujarTextos(std::string ,int  ,int  ,int  , Color );

private:
    int width_{}, height_{};
    std::string const nombre_{};
    Camera3D camera_;
};

#endif // MOTORRAYLIB_H
