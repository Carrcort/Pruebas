#include "puntajes.h"
#include "graficos.h"
#include <stdio.h>

int mejoresPuntajes[MAX_PUNTAJES];

void cargarPuntajes() {
    FILE *f = fopen("puntajes.dat", "rb");

    if(f == NULL){
        for(int i = 0; i < MAX_PUNTAJES; i++)
            mejoresPuntajes[i] = 0;
        return;
    }

    fread(mejoresPuntajes, sizeof(int), MAX_PUNTAJES, f);
    fclose(f);
}

void guardarPuntajes() {
    FILE *f = fopen("puntajes.dat", "wb");
    fwrite(mejoresPuntajes, sizeof(int), MAX_PUNTAJES, f);
    fclose(f);
}

void agregarPuntaje(int nuevo) {
    for(int i = 0; i < MAX_PUNTAJES; i++){
        if(nuevo > mejoresPuntajes[i]){

            for(int j = MAX_PUNTAJES-1; j > i; j--){
                mejoresPuntajes[j] = mejoresPuntajes[j-1];
            }

            mejoresPuntajes[i] = nuevo;
            break;
        }
    }

    guardarPuntajes();
}

void mostrarPuntajes() {
    int y = 320;
    ventana.texto(300, y-20, "TOP 5 PUNTAJES");

    for(int i = 0; i < MAX_PUNTAJES; i++){
        char txt[40];
        sprintf(txt, "%d) %d", i+1, mejoresPuntajes[i]);
        ventana.texto(300, y + i*20, txt);
    }
}
