#ifndef MENU_H
#define MENU_H
#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../ENGINES/AlmondSE/AlmondSE.h"          // Interfaz AlmondSE

class Menu : public Escena
{
public:
    Menu(std::shared_ptr<AlmondSE> soundEngine);
    ~Menu();

    void iniciarMenu();     // Inicializa las variables del menú
    void bucleMenuUpdate(); // Actualiza el menú
    void bucleMenuRender(); // Renderiza el menú

    int OpcionSeleccionada;
    int OpcionEnter;
    int UltimaOpcion;

    // Métodos virtuales de Escena sobrescritos
    void init() override
    {
        iniciarMenu();
    };
    void update() override
    {
        bucleMenuUpdate();
    };
    void render() override
    {
        bucleMenuRender();
    };

private:
    std::shared_ptr<AlmondSE> soundEngine;
    EntityManager em;
    Entity *clickMenuEntity; // Puntero a la entidad de sonido del menú
};

#endif // MENU_H
