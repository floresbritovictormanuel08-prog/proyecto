#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

// Codigos de las teclas especiales
#define TECLA_ARRIBA 72
#define TECLA_ABAJO 80
#define TECLA_ENTER 13

// Funcion para mover el cursor a la columna (x) y fila (y)
void gotoxy(int x, int y) {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;
    dwPos.X = x;
    dwPos.Y = y;
    SetConsoleCursorPosition(hCon, dwPos);
}

// Funcion para cambiar el color del texto
// Algunos colores: 7=Blanco, 10=Verde claro, 11=Cyan, 14=Amarillo, 12=Rojo
void color(int c) {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hCon, c);
}

// Funcion para ocultar el cursor parpadeante
void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 100;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

// Dibuja el menu y devuelve el numero de opcion elegida (1, 2 o 3)
int mostrarMenu() {
    int opcion = 1;
    int tecla;
    int numOpciones = 3;

    ocultarCursor();
    system("cls");

    // Titulo fijo
    color(11); // Cyan
    gotoxy(15, 3); printf("===============================");
    gotoxy(15, 4); printf("       MI JUEGO EN C           ");
    gotoxy(15, 5); printf("===============================");

    do {
        // Dibujamos las opciones
        color(opcion == 1 ? 14 : 7); // Amarillo si esta seleccionada, blanco si no
        gotoxy(20, 8); printf("%s Jugar        ", opcion == 1 ? "->" : "  ");

        color(opcion == 2 ? 14 : 7);
        gotoxy(20, 10); printf("%s Instrucciones", opcion == 2 ? "->" : "  ");

        color(opcion == 3 ? 14 : 7);
        gotoxy(20, 12); printf("%s Salir        ", opcion == 3 ? "->" : "  ");

        // Leer tecla
        tecla = getch();
        if (tecla == 0 || tecla == 224) {
            tecla = getch(); // Las flechas envian un segundo codigo
            if (tecla == TECLA_ARRIBA) {
                opcion--;
                if (opcion < 1) opcion = numOpciones;
            } else if (tecla == TECLA_ABAJO) {
                opcion++;
                if (opcion > numOpciones) opcion = 1;
            }
        }
    } while (tecla != TECLA_ENTER);

    color(7); // Restaurar color normal
    return opcion;
}

int main() {
    int eleccion;

    do {
        eleccion = mostrarMenu();
        system("cls");

        switch (eleccion) {
            case 1:
                gotoxy(15, 5);
                printf("Iniciando el juego... (Aqui va la logica de tu equipo)");
                gotoxy(15, 7);
                system("pause");
                break;

            case 2:
                gotoxy(15, 5);
                printf("INSTRUCCIONES: Usa las flechas para moverte.");
                gotoxy(15, 7);
                system("pause");
                break;

            case 3:
                gotoxy(15, 5);
                printf("Saliendo del juego. Hasta luego!\n");
                break;
        }
    } while (eleccion != 3);

    return 0;
}
printf("chao");
