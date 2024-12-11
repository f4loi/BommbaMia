#ifndef MOTORRAYLIB_H
#define MOTORRAYLIB_H

#include "raylib.h"
#include <stdexcept>
#include <string>
#include "../ECS/EntityManager.h"

class ElMotorRaylib{
    public:
    static ElMotorRaylib& CrearMotor(int const w, int const h, const std::string& n);
    ~ElMotorRaylib(); // Destructor para limpiar los recursos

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
    Camera3D camera_;   //tendremos que hacer nuestra clase propia de camara
    static ElMotorRaylib* instancia_;

    // Funciones del motor
    ElMotorRaylib(int const w, int const h, const std::string& n);  // Constructor, privado para que sea singleton
   
};

#endif // MOTORRAYLIB_H