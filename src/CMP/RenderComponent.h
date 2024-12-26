#pragma once 

#include "raylib.h"
#include "../utils/miColor.h"

/*------------------ COMPONENTES DE RENDERIZADO ------------------
 * Este componente se utiliza para renderizar las entidades en pantalla.
 * Define cómo se ven las entidades en términos de tamaño y color.
 */

struct renderComponent
{
    float size{2.0f};   // Tamaño del cubo o esfera que representa la entidad
    //Color color{WHITE}; // Color del cubo o esfera
    MiColor color{255, 255, 255, 255};
};