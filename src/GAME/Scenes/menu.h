#ifndef MENU_H
#define MENU_H

class Menu {
public:
    Menu();  // Constructor para inicializar el estado del juego
    ~Menu(); // Destructor para limpiar los recursos

    void iniciarMenu(); // Método para iniciar el juego
    void bucleMenu();    // Método principal que ejecuta el bucle del juego

private:
                // Estado del juego
};

#endif // MENU_H
