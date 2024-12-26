#ifndef MIVECTOR2_H
#define MIVECTOR2_H
#include <iostream>


class MiVector2
{
public:
    // Constructor por defecto (negro opaco)
    MiVector2() : x(0.0f), y(0.0f) {}
    ~MiVector2() = default; // Destructor para limpiar los recursos
    // Constructor con valores RGBA
    MiVector2(float xx, float yy)
        : x(xx), y(yy){}


    //variables
    float x, y; 

private:

 
};

#endif 