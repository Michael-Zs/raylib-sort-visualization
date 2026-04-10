all: main.c
	gcc main.c -o sort -lraylib -lm

3d: 3d.c
	gcc 3d.c -o 3d -lraylib -lm
