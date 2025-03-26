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
    int x{}, y{}, ancho{}, largo{};
    std::string pathSprite;
    bool isHovered{false};

};
