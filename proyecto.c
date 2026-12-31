#include <stdio.h>
#include <string.h>
int AutenticarJugador(int cedBuscada,char *claveBuscada,char *nombreout);
void MostrarTablero(char tablero[8][8],const char titulo[]);
void inicializarTablero(char tablero[8][8]);
typedef struct{
    char siglas[5];
    char nombre[25];
}Estado;

typedef struct{
    int cedula;
    char nombre[50];
    char fechaNac[12];
    char clave[15];
    char correo[40];
    char estado[25];
    char lemaODS[100];
}Registro;
typedef struct{
    int nroPartida;
    int cedula;
    char fecha[12];
    char hora[10];
    char pieza[15];
    int filaDest;
    int colDest;
    int comio;
}Jugada;

typedef struct{
    int cedula;
    char nombre[50];
    char estado[25];
    int puntos
}Puntaje;

int AutenticarJugador(int cedBuscada,char *claveBuscada,char *nombreout){
    int encontrado;
    FILE*archjug;
    Registro reg;
    encontrado=0;
    archjug=fopen("Jugadores.bin","rb");
    if(archjug==NULL){
        printf("Error:No hay jugadores registrados aun.\n");
        return 0;
    }
    while (fread(&reg,sizeof(Registro),1,archjug)==1 && encontrado==0){
           if (reg.cedula==cedBuscada && strcmp(reg.clave,claveBuscada)==0){
            strcpy(nombreout,reg.nombre);
            encontrado=1;
           }
        }
    fclose(archjug);
    return encontrado;
}
void inicializarTablero(char tablero[8][8]) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            tablero[i][j] = ' ';
        }
    }
}

void mostrarTablero(char tablero[8][8], const char titulo[]) {
    int i, j;

    printf("------------------------------------------\n");
    printf("%s\n", titulo);
    printf("    1   2   3   4   5   6   7   8\n");

    for (i = 0; i < 8; i++) {
        printf("%d |", i + 1);
        for (j = 0; j < 8; j++) {
            printf(" %c |", tablero[i][j]);
        }
        printf("\n");
    }
    printf("------------------------------------------\n");
}
