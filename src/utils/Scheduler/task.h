/*
 * task.cpp
 *
 * Clase en la cual se crea el formato de la task para utilizar en el scheduler.
 * Sus parametros van a ser la funcion a ejecutar, la frecuencia con la que se ejecutara y la fase en la que se ejecutara.
 *
 */

#pragma once

#include <functional>

class Task
{
public:
    Task(std::function<void()> funcion, int frecuencia, int fase) : funcion(funcion), frecuencia(frecuencia), fase(fase) {}
    void setFuncion(std::function<void()> funcion) { this->funcion = funcion; }
    void setFrecuencia(int frecuencia) { this->frecuencia = frecuencia; }
    void setFase(int fase) { this->fase = fase; }
    int getFrecuencia() { return frecuencia; }
    int getfase() { return fase; }
    std::function<void()> getFuncion() { return funcion; }

private:
    std::function<void()> funcion;
    int frecuencia;
    int fase;
};