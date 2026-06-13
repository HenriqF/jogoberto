#include "rlib/raylib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define S_WIDTH 800
#define S_HEIGHT 800
#define G_CONSTRAINT 100

#define TARGET_FPS 240
#define TARGET_CALC 30
int simulate_phys_qtd = TARGET_FPS / TARGET_CALC;
int phys_frames_counter = 0;




#define GRAVIDADE 0.98
#define BOUNCE_LOSS 0.35
#define FRICT_LOSS 0.90

#define MAX_BOLAS 250
#define BOLA_SIZE 20
typedef struct {
    float x, y;

    float vx, vy;

    int size;
    Color cor;
} Bola;
Bola* bolas;
int bolas_i = 0;

char fps_buf[25];

int mousex, mousey;
int mouse_released = 1;

