MAIN=main.c
COMPILER=gcc
APP=main.exe
GRAPHICS_H=graficos.h
GRAPHICS_LIB=graficos.o
GRAPHICS_SRC=graficos.c
WIN_FLAGS=-mwindows
run: $(APP)
	./$(APP)

$(APP): $(MAIN) $(GRAPHICS_H) $(GRAPHICS_LIB) puntajes.o
	$(COMPILER) -o $(APP) $(GRAPHICS_LIB) $(MAIN) puntajes.o $(WIN_FLAGS)

$(GRAPHICS_LIB): $(GRAPHICS_H) $(GRAPHICS_SRC)
	$(COMPILER) -c $(GRAPHICS_SRC) -o $(GRAPHICS_LIB)

puntajes.o: puntajes.h puntajes.c
	gcc -c puntajes.c -o puntajes.o

clean: 
	del $(APP) $(GRAPHICS_LIB) puntajes.o