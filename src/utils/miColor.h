#ifndef MICOLOR_H
#define MICOLOR_H
#include <iostream>


class MiColor
{
public:
    // Constructor por defecto (negro opaco)
    MiColor() : r(0), g(0), b(0), a(255) {}
    ~MiColor() = default; // Destructor para limpiar los recursos
    // Constructor con valores RGBA
    MiColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
        : r(red), g(green), b(blue), a(alpha) {}

    
    // Cambia color desde valores RGBA
    void set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
    {
        r = red;
        g = green;
        b = blue;
        a = alpha;
    }

    // Cambiar valor alpha
    void setAlpha( unsigned char alpha)
    {
        a = alpha;
    }

    //variables
    unsigned char r, g, b, a; // Componentes RGBA como enteros (0-255)

private:

 
};

#endif 