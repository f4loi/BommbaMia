/*
 *
 * Scheduler.h
 * Definicion de los metodos de la clase Scheduler.
 */

#pragma once
#include <vector>
#include "task.h"

class Scheduler
{
private:
    std::vector<Task> tareas;
    int frameCont = 0;

public:
    /*
     * Metodo: addTask
     * Funcion: Metodo para agregar una tarea al Scheduler.
     * INPUTS: Task tarea -> se le pasa uan tarea de la clase Task.
     * OUTPUT: void
     */
    void addTask(Task &tarea);

    /*
     * Metodo: update
     * Funcion: Metodo para actualizar el Scheduler.
     * INPUTS: void
     * OUTPUT: void
     */
    void update();

    /*
     * Metodo: getFrameCont
     * Funcion: Metodo para obtener el frameCont.
     * INPUTS: void
     * OUTPUT: int
     */
    int getFrameCount();

    /*
     * Metodo: clearTasks
     * Funcion: Metodo para limpiar las tareas del Scheduler.
     * INPUTS: void
     * OUTPUT: void
     */
    void clearTasks();
};