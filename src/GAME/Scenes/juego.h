#ifndef JUEGO_H
#define JUEGO_H

#include "../../ENGINES/ECS/EntityManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h"

class Juego {
public:
    Juego();  // Constructor para inicializar el estado del juego
    ~Juego(); // Destructor para limpiar los recursos

    void iniciar(); // Método para iniciar el juego
    void game();    // Método principal que ejecuta el bucle del juego

private:
    EntityManager em;         // Gestor de entidades
    ElMotorRaylib motorRaylib; // Motor gráfico
    bool jugando;             // Estado del juego
};

#endif // JUEGO_H
