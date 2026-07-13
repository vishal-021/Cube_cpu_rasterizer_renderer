# 1. Safely grab all .c files inside the src folder
SRCS = $(wildcard src/*.c)

build:
	gcc -Wall -std=c99 src/main.c src/display.c src/vector.c src/mesh.c -o renderer.exe -I. -L. -lSDL3 -lm
run:
	renderer.exe

clean:
	del renderer.exe