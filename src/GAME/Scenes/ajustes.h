#ifndef AJUSTES_H
#define AJUSTES_H
#include "escena.h"
#include "sceneManager.h"
#include "../../ENGINES/GraphicEngine/motorGrafico.h" // Motor gráfico
#include "../../Sys/SoundSystem.h"

class Ajustes : public Escena
{
public:
    Ajustes();
    ~Ajustes();

    void iniciarAjustes();     // Inicializa las variables del menú
    void bucleAjustesUpdate(); // Actualiza el menú
    void bucleAjustesRender(); // Renderiza el menú

    // Métodos virtuales de Escena sobrescritos
    void init() override
    {
        iniciarAjustes();
    };
    void update() override
    {
        bucleAjustesUpdate();
    };
    void render() override
    {
        bucleAjustesRender();
    };

    void volumenMusica(); // Ajusta el volumen de la música
    void volumenSFX();    // Ajusta el volumen de los efectos de sonido

    // variables
    float valor_musica = 0.78;
    float valor_sfx = 0.78;

private:
    std::unique_ptr<SoundSystem> soundSystem;
    EntityManager em;

};

#endif