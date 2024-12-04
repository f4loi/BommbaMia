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


private:
    int width_{}, height_{};
    std::string const nombre_{};
};

#endif // MOTORRAYLIB_H
