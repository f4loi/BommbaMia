#ifndef MIVECTOR3_H
#define MIVECTOR3_H
#include <iostream>


class MiVector3
{
public:
    // Constructor por defecto (negro opaco)
    MiVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    ~MiVector3() = default; // Destructor para limpiar los recursos
    // Constructor con valores RGBA
    MiVector3(float xx, float yy, float zz)
        : x(xx), y(yy), z(zz){}


    //variables
    float x, y, z; 

private:

 
};

#endif 