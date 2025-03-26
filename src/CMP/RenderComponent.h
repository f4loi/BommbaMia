#pragma once 

#include "../utils/miColor.h"

/**
 * @brief Componente de renderizado.
 *
 * Este componente se utiliza para definir la apariencia visual de una entidad
 * en pantalla, especificando su tamaño y color.
 */
struct renderComponent
{
    float size{2.0f};         ///< Tamaño del cubo o esfera que representa la entidad.
    MiColor color{255, 255, 255, 255}; ///< Color del objeto, definido en formato RGBA.


    //BOTONES
    int x{}, y{}, ancho{}, largo{};
    std::string pathSprite;
    bool isHovered{false};

};
