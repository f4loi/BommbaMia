#ifndef MENU_H
#define MENU_H

#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h"
#include "../../ENGINES/AlmondSE/AlmondSE.h"
#include "../../ENGINES/GraphicEngine/GUIButton.h"
#include "../../ENGINES/GraphicEngine/GUIManager.h"
#include <memory>

class Menu : public Escena
{
public:
    Menu(std::shared_ptr<AlmondSE> soundEngine);
    ~Menu();

    // Métodos principales
    void iniciarMenu();     // Inicializa las variables del menú
    void bucleMenuUpdate(); // Actualiza el menú
    void bucleMenuRender(); // Renderiza el menú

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
    std::shared_ptr<AlmondSE> soundEngine; // Motor de sonido
    EntityManager em;                      // Administrador de entidades
    Entity *clickMenuEntity;               // Puntero a la entidad de sonido del menú

    GUIManager guiManager; // Administrador de la interfaz gráfica

    void manejarClicBoton(); // Manejar acciones de clics
};

#endif // MENU_H
