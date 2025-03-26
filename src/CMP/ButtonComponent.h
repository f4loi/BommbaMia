#pragma once
#include <string>
/**
 * @brief Componente para botones.
 *
 * 
 * Este componente se utiliza para definir la apariencia visual de un botón
 * en pantalla, especificando su tamaño, posición y textura.
 */
struct buttonComponent
{
    //BOTONES
    float x{200}, y{200}, ancho{200}, largo{200};
    std::string pathSprite;
    bool isHovered{false};

};
