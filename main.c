#include "graficos.h"
#include "puntajes.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#define GRAVEDAD 1

int main()
{
    srand(time(NULL));

    // IMAGENES
    Imagen *title  = ventana.creaImagenConMascara("LOKOZ.bmp", "LOKOZMASK.bmp");
    Imagen *title2 = ventana.creaImagenConMascara("PATOZ.bmp", "PATOZMASK.bmp");
    Imagen *jugar  = ventana.creaImagen("JUGAR.bmp");
    Imagen *jugarB = ventana.creaImagen("JUGARB.bmp");
    Imagen *Fondo  = ventana.creaImagen("Fondoejem.bmp");
    Imagen *Poli   = ventana.creaImagenConMascara("POLI.bmp","POLIMASK.bmp");
    Imagen *PoliIZQ = ventana.creaImagenConMascara("POLIIZQ.bmp","POLIIZQMASK.bmp");
    Imagen *MIRA = ventana.creaImagenConMascara("MIRA.bmp","MIRAMASK.bmp");
    Imagen *MIRA2 = ventana.creaImagenConMascara("MIRA2.bmp","MIRA2MASK.bmp");

    //FRAMES DE LOS PATOS 

    Imagen *PF1 = ventana.creaImagenConMascara("PFRAME1.bmp","PFRAME1MASK.bmp");
    Imagen *PF2 = ventana.creaImagenConMascara("PFRAME2.bmp","PFRAME2MASK.bmp");
    Imagen *PF3 = ventana.creaImagenConMascara("PFRAME3.bmp","PFRAME3MASK.bmp");
    Imagen *PF4 = ventana.creaImagenConMascara("PFRAME4.bmp","PFRAME4MASK.bmp");
    Imagen *PF5 = ventana.creaImagenConMascara("PFRAME5.bmp","PFRAME5MASK.bmp");
    Imagen *PF6 = ventana.creaImagenConMascara("PFRAME6.bmp","PFRAME6MASK.bmp");

    Imagen *framesPato[6] = {PF1,PF2,PF3,PF4,PF5,PF6};

    // VARIABLES
    int TeclaA; //TECLA ACTUAL
    bool FS = false; //PANTALLA COMPLETA
    int RCTX1,RCTX2,RCTY1,RCTY2; //BOTON MENU
    int rx,ry; //RATON
    int estado = 0; //ESTADOS DEL JUEGO
    bool clickAnterior = false; //PARA QUE TENGO COOLDOWN EL CLICK
    int puntos=0;
    bool mira;
    int timerD=0;


    // ======= VARIABLES DEL BURRO =======
    int salto = -15;
    int burroW = 125;
    int burroH = 125;

    int hbW = 80;
    int hbH = 80;

    int pisoBURRO = 369;

    int HBburroX1=100, HBburroY1=100, HBburroX2=150, HBburroY2=150;

    int PIBurroX = 319;
    int PIBurroY = 335;

    int desp = 2;
    bool movimiento = true;
    // ================================

    // PATOS
    typedef struct Patos{
        int x,y;
        int ancho,alto;
        int velX, velY;
        bool activo;
        bool cayendo;
       
        int frame;
        int contadorFrame;
    
    } Patos;

    Patos patos[15];

    for(int i = 0; i<15 ; i++){
        patos[i].activo=false;
        patos[i].cayendo=false;
        patos[i].velX=0;
        patos[i].velY=0;
        patos[i].x=0;
        patos[i].y=0;
        patos[i].ancho=100;
        patos[i].alto=100;

        patos[i].frame=0;
        patos[i].contadorFrame=0;
    }

    int contador = 0;

    ventana.tamanioVentana(800, 500);

    cargarPuntajes();

    // ================= WHILE PRINCIPAL =================
    while (1) {

    

        //LEER NADAMAS UN CLICK
        bool clickActual = ventana.ratonBotonIzquierdo();
        bool disparo = (clickActual && !clickAnterior);
        clickAnterior = clickActual;

        //GUIA PARA CORDS
        if (ventana.raton(&rx, &ry)) {
            ventana.imprimeEnConsola("Mouse: (%d, %d)\n", rx, ry);
        }

        ventana.color(COLORES.NEGRO);
        ventana.limpiaVentana(); //LIMPIAR VENTANA

        TeclaA = ventana.teclaPresionada(); //LEER TECLA ACTUAL

        //CERRAR JUEGO
        if (TeclaA == TECLAS.ESCAPE) {
            ventana.cierraVentana();
        }

        //PANTALLA GRANDE
        if (TeclaA == TECLAS.ENTER) {
            FS = !FS;
            ventana.pantallaCompleta(FS);
        }

        //FONDO
        ventana.muestraImagenEscalada(0, 0, ventana.anchoVentana(), ventana.altoVentana(), Fondo);

        

        // ===== MENÚ =====
        if (estado == 0)
        {
            //TAMAÑOS PARA LOS TITULOS
            int escW = 400;
            int escH = 250;
            int espacio = 10;
            int anchoTotal = escW + espacio + escW;
            int xInicio = (ventana.anchoVentana() - anchoTotal) / 2;
            int y = 10;

            //MOSTRAR LOS TITULOS
            ventana.muestraImagenEscalada(xInicio, y, escW, escH, title2);
            ventana.muestraImagenEscalada(xInicio + escW + espacio, y, escW, escH, title);

            RCTX1 = (ventana.anchoVentana()/2) - 250;
            RCTY1 = (ventana.altoVentana()/2) - 40;
            RCTX2 = (ventana.anchoVentana()/2) + 250;
            RCTY2 = (ventana.altoVentana()/2) + 50;

            ventana.rectanguloRelleno(RCTX1, RCTY1, RCTX2, RCTY2);
            ventana.muestraImagen(RCTX1, RCTY1, jugar);

            mostrarPuntajes();

            bool dentro = ventana.raton(&rx, &ry);

            if(dentro){
                if(rx>=RCTX1 && rx<=RCTX2 && ry>=RCTY1 && ry<=RCTY2){
                    ventana.muestraImagen(RCTX1, RCTY1, jugarB);
                    if(ventana.ratonBotonIzquierdo()){
                        estado = 1;
                        puntos=0;
                    }
                }
            }
        }

        pisoBURRO = ventana.altoVentana() - burroH -10;

        // ===== JUEGO =====
        if (estado == 1)
        {
        

            ventana.texto(10, 10, "EL JUEGO HA INICIADO");

            PIBurroY += salto;
            salto += GRAVEDAD;

      
            if (PIBurroY >= pisoBURRO){
                PIBurroY = pisoBURRO;
                salto = 0; 
            }

            if(movimiento){
                if(PIBurroX+burroW <= ventana.anchoVentana()){  
                    PIBurroX +=desp;
                    ventana.muestraImagenEscalada(PIBurroX, PIBurroY, burroW, burroH, Poli);
                }else{
                    movimiento=false;
                }
            }else{
                if(PIBurroX >=0){
                    PIBurroX-=desp;
                    ventana.muestraImagenEscalada(PIBurroX, PIBurroY, burroW, burroH, PoliIZQ);
                }else{
                    movimiento=true;
                }
            }

            // HITBOX
            HBburroX1 = PIBurroX + (burroW - hbW) / 2;
            HBburroY1 = PIBurroY + (burroH - hbH) / 2;
            HBburroX2 = HBburroX1 + hbW;
            HBburroY2 = HBburroY1 + hbH;

           

            // FOR DE LOS PATOS PARA SU ANIMACION
            for(int i = 0; i < 15; i++){
                 if(patos[i].activo)
    {
        // ANIMACIÓN
        patos[i].contadorFrame++;
        if(patos[i].contadorFrame >= 6) // Cambia cada 6 ciclos
        {
            patos[i].contadorFrame = 0;
            patos[i].frame++;

            if(patos[i].frame >= 6)    // Regresar al frame 0
                patos[i].frame = 0;
        }

        Imagen *img = framesPato[patos[i].frame];

        ventana.muestraImagenEscalada(
            patos[i].x,
            patos[i].y,
            patos[i].ancho,
            patos[i].alto,
            img
        );
    }
}

    // ===== MIRA =====
   if (!disparo) {
                timerD = 120;  // duración de la animación de disparo (MIRA2)
            }

            if (timerD > 0) {
                ventana.muestraImagen(
                    rx - ventana.anchoImagen(MIRA2) / 2,
                    ry - ventana.altoImagen(MIRA2) / 2,
                    MIRA2
                );
                timerD--;
            } else {
                ventana.muestraImagen(
                    rx - ventana.anchoImagen(MIRA) / 2,
                    ry - ventana.altoImagen(MIRA) / 2,
                    MIRA
                );
            }

            //CONTADOR
            contador++;

            //SPAWNER DE PATOS
            if(contador == 100){
                for(int i = 0; i<15;i++){
                    
                    if(patos[i].activo == false){

                        patos[i].velX= 2 + rand () % 10;
                        patos[i].velY= 2 + rand () % 10;

                        patos[i].activo = true;

                        //SPAWNS
                        int spawn=  1 + rand() % 4;
                        int spawnlados=  rand () % (ventana.altoVentana() - pisoBURRO);
                        int spawnBases=  rand () % (ventana.anchoVentana());

                        //X LA IZQUIERDA
                        if(spawn == 1){
                            patos[i].x = 0;
                            patos[i].y = spawnlados;
            
                        }

                        //X LA DERECHA
                        else if (spawn == 2) {
                            patos[i].x = ventana.anchoVentana();
                            patos[i].y = spawnlados;

                            patos[i].velX= -patos[i].velX;

                        }

                        //X ARRIBA
                        else if (spawn == 3){
                            patos[i].x= spawnBases;
                            patos[i].y=0;


                        }
                        //X ABAJO
                        else if(spawn == 4){
                            patos[i].x=spawnBases;
                            patos[i].y=ventana.altoVentana();

                            patos[i].velY= -patos[i].velY;
                        }

                        break;
                    }
                }
                contador=0;
            } //LLAVE DEL SPAWNER

            //MOVIMIENTO DE LOS PATOS
            for(int i = 0; i<15;i++) {

            //PATO CAYENDOSE

            if(patos[i].cayendo){    
            patos[i].y += 17;
                                    
            if(patos[i].y >= ventana.altoVentana())
            {
            patos[i].activo=false;
            patos[i].cayendo=false;

            }                                    
    }
                

                //PATOS VIVOS
               else if(patos[i].activo== true){

                    patos[i].x += patos[i].velX;
                    patos[i].y += patos[i].velY;

                    //SI CHOCA CON LA PARED IZQUIERDA
                    if(patos[i].x <= 0){
                        patos[i].x=0;
                        patos[i].velX=-patos[i].velX;
                    }

                    //PARED DERECHA
                    if(patos[i].x + patos[i].ancho >= ventana.anchoVentana()) {
                        patos[i].x= ventana.anchoVentana() - patos[i].ancho;
                        patos[i].velX= -patos[i].velX;
                    }

                    //ARRIBA
                    if(patos[i].y <= 0){
                        patos[i].y=0;
                        patos[i].velY = -patos[i].velY;
                    }

                    //ABAJO
                    if(patos[i].y + patos[i].alto >= ventana.altoVentana()) {

                        patos[i].y=ventana.altoVentana()-patos[i].alto;
                        patos[i].velY= -patos[i].velY;

                    }
                    //MATAR PATOS
                     mira = ventana.raton(&rx,&ry);

                    if(mira){



                        if(rx>= patos[i].x && rx<= patos[i].x + patos[i].ancho && ry >= patos[i].y && ry <= patos[i].y + patos[i].alto){
                            if(disparo) {
                                //CAIDA DEL PATO
                                patos[i].cayendo=true;
                                patos[i].velX =0;
                                patos[i].velY=0;
                                puntos++;
                            }
                        }
                    } //AK TERMINA MATAR PATOS
                }
            }
            
            //VOLVER AL MENU
            if(TeclaA== TECLAS.LETRA_M){
                estado=0;
                 agregarPuntaje(puntos);
            }

        } //  AQUÍ se cierra correctamente estado == 1

        ventana.actualizaVentana();
        ventana.espera(10);

        

    } //  AQUÍ se cierra correctamente el while

    return 0;
}
