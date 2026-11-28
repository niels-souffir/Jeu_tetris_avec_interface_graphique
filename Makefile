CC = gcc
CFLAGS = -g -Wall

OS := $(shell uname -s)

ifeq ($(OS),Darwin)
    SDL_CFLAGS = -I$(shell brew --prefix)/include
    SDL_LDFLAGS = -L$(shell brew --prefix)/lib
endif

SDL_LIBS = -lSDL2 -lSDL2_ttf -lSDL2_image

.PHONY: all sdl ascii clean

all: sdl

sdl:
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -DTAVALIDE fichier.c main.c -o tetriste $(SDL_LDFLAGS) $(SDL_LIBS)

ascii:
	$(CC) $(CFLAGS) -DTECONTENT fichier.c main.c -o tetriste

clean:
	rm -f *.o tetriste