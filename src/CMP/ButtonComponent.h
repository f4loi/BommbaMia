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
    int id{0};
    float x{200}, y{200}, ancho{200}, largo{200};
    std::string pathSprite;
    std::string pathHovered;
    std::string auxiliarArenderear;
    bool isHovered{false};
    

};
