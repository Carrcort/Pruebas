#ifndef PUNTAJES_H
#define PUNTAJES_H

#define MAX_PUNTAJES 5

extern int mejoresPuntajes[MAX_PUNTAJES];

// PROTOTIPOS
void cargarPuntajes();
void guardarPuntajes();
void agregarPuntaje(int nuevo);
void mostrarPuntajes();

#endif
