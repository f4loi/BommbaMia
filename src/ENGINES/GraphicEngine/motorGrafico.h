#ifndef MOTORRAYLIB_H
#define MOTORRAYLIB_H

//#include "raylib.h"                       // Biblioteca gráfica Raylib
#include <stdexcept>                      // Manejo de excepciones
#include <string>                         // Uso de cadenas de texto
#include "../../AlmondGE/EntityManager.h" // Gestión de entidades del juego
#include "../../utils/miVector3.h"
#include "../../utils/CronoManager.h"
#include "../../Sys/MapSystem.h"
#include "../../Sys/FisicaSystem.h"
#include <vector>
#include "BellotaEngine/BellotaEngine.h"

#include <GLFW/glfw3.h> // Will drag system OpenGL headers

#include "AlmondParticula.h"

extern bool enableMoveOrDie;
extern bool PausarJuego;

/*
    Clase: ElMotorRaylib
    ---------------------
    Clase singleton que encapsula las funciones principales del motor gráfico utilizando Raylib.
    Se encarga de inicializar la ventana, renderizar entidades, gestionar la cámara y dibujar elementos
    como el mapa, HUD, y otros gráficos en pantalla.
*/
class ElMotorRaylib
{
public:
    
    /*
        Método: CrearMotor
        -------------------
        Método estático para inicializar una instancia única del motor gráfico.
        INPUTS:
            - w: Ancho de la ventana (int).
            - h: Alto de la ventana (int).
            - n: Nombre de la ventana (std::string).
        OUTPUT:
            - Referencia a la instancia única del motor gráfico.
        EXCEPCIÓN: Lanza std::runtime_error si ya existe una instancia del motor.
    */
    static ElMotorRaylib &CrearMotor(int const w, int const h, const std::string &n);

    /*
        Destructor: ~ElMotorRaylib
        ---------------------------
        Destructor que cierra la ventana y libera los recursos asociados al motor gráfico.
    */
    ~ElMotorRaylib();

    /*
        Método: run
        ------------
        Verifica si la ventana está abierta.
        OUTPUT:
            - true: La ventana sigue abierta.
            - false: La ventana está cerrada.
    */
    bool run();

    /*
        Método: closeMotor
        -------------------
        Cierra el motor gráfico y libera los recursos asociados.
    */
    void closeMotor();

    /*
        Método: empezarEscena
        ----------------------
        Inicia el proceso de renderizado de una escena y limpia el fondo.
    */
    void empezarEscena();

    /*
        Método: acabarEscena
        ---------------------
        Finaliza el proceso de renderizado de una escena.
    */
    void acabarEscena();

    /*
        Método: dibujaEntidad
        ----------------------
        Renderiza una entidad en función de su tipo (jugador, bomba, bloque destructible).
        INPUTS:
            - em: EntityManager que gestiona las entidades.
            - e: Referencia constante a la entidad a renderizar.
            - physics: el sistema de fisicas
    */
    void dibujaEntidad(EntityManager &em, Entity const &e, const FisicaSystem &physics);

    /*
        Método: dibujaMapa
        -------------------
        Renderiza el mapa, incluyendo el suelo, la cuadrícula, y los bloques.
    */
    void dibujaMapa(const std::vector<std::vector<int>> &);

    /*
        Método: dibujaBloquesDestruibles
        ---------------------------------
        Renderiza los bloques destruibles.
        INPUTS:
            - em: EntityManager para gestionar las entidades de los bloques destruibles.
    */
    void dibujaBloquesDestruibles(EntityManager &em, const std::vector<std::vector<int>> &);

    /*
        Método: dibujaHud
        ------------------
        Renderiza el HUD del juego, incluyendo un contador de tiempo y otros elementos gráficos.
    */
    void dibujaHud(float);

    /*
        Método: gameRender
        -------------------
        Renderiza todos los elementos del juego, incluyendo el mapa, las entidades, el HUD,
        y otros elementos en pantalla.
        INPUTS:
            - em: EntityManager con las entidades del juego.
            - seleccionActual: Elemento seleccionado en el menú de power-ups.
            - ¿tiempo de juego?
            - matriz del mapa
            - contador para los 3 segundos iniciales
            - sistema de fisicas
            -bool de si la animacion esta en marcha
    */
    void gameRender(EntityManager &em, int seleccionActual, float, MapSystem &mapMatrix, int, const FisicaSystem &physics, bool perdido, bool &animacion, bool pintura);

    void menuRender(EntityManager &em,  const FisicaSystem &physics);

    /*
        Método: iniciarMotor
        ---------------------
        Inicializa el motor gráfico configurando la cámara y estableciendo los FPS objetivo.
    */
    void iniciarMotor();

    /*
        Método: configurarCamara
        -------------------------
        Configura la posición, objetivo, y proyección de la cámara.
    */
    void configurarCamara();

    /*
        Métodos de renderizado básicos (Fachada)
        ----------------------------------------
        Métodos que encapsulan las funciones de Raylib para facilitar el renderizado de cubos, esferas,
        planos, triángulos, textos, lineas3D, rectangulos y circulos. Permiten modificar fácilmente la implementación sin afectar el resto del código.
    */
    void DibujarCubo(MiVector3 position, double width, double height, double length, MiColor color);
    void DibujarAlambresCubo(MiVector3 position, double width, double height, double length, MiColor color);
    void DibujarEsfera(MiVector3 position, double radius, MiColor color);
    void DibujarPlanos(MiVector3 center, MiVector2 size, MiColor color);
    void DibujarTriangulos(MiVector2 p1, MiVector2 p2, MiVector2 p3, MiColor color);
    void DibujarTextos(std::string texto, int x, int y, int tamanyoFuente, MiColor color);
    void DibujarLinea3D(MiVector3 startPos, MiVector3 endPos, MiColor color);
    void DibujarRectangulo(int posX, int posY, int width, int height, MiColor color);
    void DibujarCirculo(int posX, int posY, int radio, MiColor color);

    /*
        Método: dibujarCuadricula
        --------------------------
        Renderiza una cuadrícula sobre el mapa.
        INPUTS:
            - tileSize: Tamaño de cada celda de la cuadrícula.
            - gridWidth: Número de celdas en el ancho.
            - gridHeight: Número de celdas en el alto.
    */
    void dibujarCuadricula(float tileSize, int gridWidth, int gridHeight);

    /*
        Método: manejarTiempoJuego
        ---------------------------
        Actualiza el tiempo restante del juego.
    */
    void manejarTiempoJuego();

    /*
        Método: PintaTiempoJuego
        -------------------------
        Renderiza el tiempo restante del juego en pantalla.
    */
    void PintaTiempoJuego(float);

    /*
        Métodos de modo 3D
        -------------------
        Inician y finalizan el modo 3D para renderizar escenas tridimensionales.
    */
    void EmpezarModo3D();
    void AcabarModo3D();

    /*
       Métodos gettters
       -------------------
       DevuelvenVariables del juego;
   */
    int GetAlturaPantalla();
    int GetAnchuraPantalla();

    /*
        Método: introRender
        ---------------------------
        Renderiza la intro del juego
        INPUTS:
            - el canal alpha para la transparencia del color
            -bool para saber si pintar ya las pantallas de carga
    */
    void introRender(float, bool);

    /*
        Método: dibujaTiempoInicial
        ---------------------------
        Controla el tiempo inicial y el dibujado de los numeros de 3,2,1
        INPUTS:
            - el tiempo transcurrido para contabilizar los tres segundos
            - bool de si la animacion a acabado
    */
    void dibujaTiempoInicial(int, bool);

    /*
        Método: dibujaBarraMoveOrDie
        ---------------------------
        Dibuja la barra del move or die
        INPUTS:
            - el entitymanager, para obtener el jugador
    */
    void dibujaBarraMoveOrDie(EntityManager &em);

    /*
        Métodos controlador del debbuger
        -------------------
        Activa o desactiva el debbuger pulsando la q;
    */
    void ActivaPintadoDebbuger();

    /*
        Método: ajustesRender
        ---------------------------
        Renderiza los ajustes del juego
        INPUTS:
        - valor de la gridslide
    */
    float ajustesRenderMusica(float value);
    float ajustesRenderSFX(float value);

    /*
        Método: dibujaGameover
        ---------------------------
        Renderiza la partida cuando has perdido
        INPUTS:
        - valor del bool de si ha perdido
    */
    void dibujaGameover(bool perdido);

    /*
       Método: animacionInicio
       ---------------------------
       Hace la animacion del inicio de la partida
       INPUTS:
       - valor del bool de si la animacion esta haciendose
   */
    void animacionInicio(bool &animacion);

    MiVector2 ObtenerPosicionMouse();

    // Verifica si un botón del mouse está siendo presionado
    bool BotonMousePresionado(int boton);

    // Verifica si un botón del mouse está siendo soltado
    bool BotonMouseSoltado(int boton);

    int CalcularAnchoTexto(const std::string &texto, int tamanyoFuente);

    void DibujarRombo(int posX, int posY, int width, int height, MiColor color);

    void CargarTextura(const std::string &nombre, const std::string &ruta);
    void DibujarTextura(const std::string &nombre, float x, float y, float escala = 1.0f, float rotacion = 0.0f, MiColor color = {255, 255, 255, 255});
    void LiberarTexturas();

    void pintarCuadrados(MapSystem &mapMatrix);

    BellotaEngine& getMotorDeJuego();
    void pintarDecoraciones();
    void pintarDecoracionesClasico();
    bool IsMouseOver(float x, float y, float width, float height, const std::string &nombre);
    void winRender(EntityManager &em, const FisicaSystem &physics);
    void gameOverRender(EntityManager &em, const FisicaSystem &physics);
    void controlesRender(EntityManager &em, const FisicaSystem &physics);
    void mostrarInstrucciones(bool& ani, const int imagen);
    void resetAnimacion();
    void ResetDibujadoDeMapa();

//------------------------METODOS SELECCION--------------------------

 /*
        Metodo : SeleccionRender
        -------------------
        Renderiza la seleccion de personajes
    */
   void SeleccionRender(EntityManager &em, const FisicaSystem &physics);

    /*
    Metodo : initCamara
    -------------------
    Inicializa la camara
    */
    void initCamara();

    void noDibujaEntidad(EntityManager &em, Entity const &e, const FisicaSystem &physics);
    void pintaALosPersonajes(EntityManager &em, const FisicaSystem &physics,int nu);
    void activaDibujado(EntityManager &em, Entity const &e, const FisicaSystem &physics);
    void desactivaDibujado(EntityManager &em, Entity const &e, const FisicaSystem &physics);
    void despintaALosPersonajes(EntityManager &em, const FisicaSystem &physics, int nu);

//-------------------------------------------------------------------


//----------------------CRONOMANAGER-------------------//
    void iniciarCrono();
    bool canUpdate();
    bool canRender();
    double getDeltaTime();
    int getCurrentFPS();
    void tick();
    double getFixedDeltaTime() const;
//-----------------------------------------------------//

    void ConfigurarLuces();

    void crearParticulasGame();
    void generarHumo(glm::vec3 origen, int cantidad);
    void generarExplosion(glm::vec3 origen, int cantidad);
    void generarChispas(glm::vec3 origen, int cantidad);

    void cargarTodosLosRecursos();
    
private:

    BellotaEngine MotorDeJuegoPropio;
    /*
        Constructor: ElMotorRaylib
        ---------------------------
        Constructor privado para garantizar que la clase siga el patrón singleton.
        INPUTS:
            - w: Ancho de la ventana (int).
            - h: Alto de la ventana (int).
            - n: Nombre de la ventana (std::string).
    */
    ElMotorRaylib(int const w, int const h, const std::string &n);

    // Dimensiones de la ventana
    int width_{}, height_{};

    // Nombre de la ventana
    std::string const nombre_{};

    // Cámara 3D
    Camera3D camera_;

    /* Variables para la gestión del tiempo de juego
    int contadorCuadrosJuego = 0;
    const int cuadrosMaximosJuego = 10800; // Máximo de cuadros por partida (equivalente a 3 minutos)
    bool compruebaJuego;
    int minutosDeJuego = 3;*/

    // Instancia única del motor (Singleton)
    static ElMotorRaylib *instancia_;

    // para los tres segundos del inicio
    Texture2D tres;
    Texture2D dos;
    Texture2D uno;
    Texture2D logoTexture;
    Texture2D GameOver;
    CronoManager cronoManager;

    std::unordered_map<std::string, Texture2D> texturasCargadas; // Almacena las texturas cargadas por nombre

    bool cargado = false;
    bool seleccionBool = false;
    // para pintar o no el debugger
    bool pintaDebugger;
    bool show_debugger_window = true;

    /*
        Método: ImGuiRendeUI
        ---------------------------
        Pinta el debugger
        INPUTS:
            - entitymanager
            - matriz del juego
    */
    void ImGuiRendeUI(EntityManager &em, MapSystem &mapMatrix,  FisicaSystem  const &fisicasys);

    bool teclaQ_presionada = false;
    EntityManager em;
    bool animacion2 = false;

    //variable para cargar el mapa al arbol una unica vez
    bool mapaPintado = false;
    bool iniciadoYa = false;

    std::vector<AlmondParticula> particulas;

    //Pantalla de carga
    int tiempoPantallaDeCargaPuntos = 0;
};

#endif // MOTORRAYLIB_H
