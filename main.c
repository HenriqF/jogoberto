#include "main.h"

void update_fps_buf(){
    snprintf(fps_buf, 25, "%d fips", GetFPS());
}

void update_mouse_pos(){
    Vector2 p = GetMousePosition();
    mousex = (int)p.x;
    mousey = (int)p.y;
}


void create_bola(int random){
    if (!random){
        if (bolas_i < MAX_BOLAS) bolas[bolas_i++] = (Bola){mousex, mousey, 0, 0, BOLA_SIZE, BLACK};
        return;
    }
    int max = 20;
    int min = -20;

    int rx = (rand() % (max - min + 1)) + min;
    int ry = (rand() % (max - min + 1)) + min;

    if (bolas_i < MAX_BOLAS) bolas[bolas_i++] = (Bola){mousex, mousey, rx, ry, BOLA_SIZE, BLACK};
    
}

int hitting_ground(Bola* bola){
    int h = S_HEIGHT-G_CONSTRAINT;
    if (bola->y+BOLA_SIZE >= h) return 1;

    return 0;
}
int hitting_wall(Bola* bola){
    int w = S_WIDTH-G_CONSTRAINT;
    int ow = G_CONSTRAINT;
    if(bola->x+BOLA_SIZE > w || bola->x-BOLA_SIZE < ow) return 1;

    return 0;
}


float squared(float x){
    return x * x;
}
void normalize(Vector2* v){
    float magnitude = sqrt(squared(v->x) + squared(v->y));
    v->x = v->x / magnitude;
    v->y = v->y / magnitude;
}


int hit_something(Bola* bola){
    for (int i = 0; i < bolas_i; i++){
        Bola* dola = &bolas[i];

        if (dola == bola) continue;


        float dx = dola->x - bola->x;
        float dy = dola->y- bola->y;
        float distancia = squared(dx) + squared(dy);

        float overlap = 0.5 * (2*BOLA_SIZE - distancia);

        if (distancia <= squared(BOLA_SIZE+BOLA_SIZE)){
            Vector2 nc = {dx / distancia, dy /distancia};
            Vector2 normal = nc;
            normalize(&normal);
            
            dola->x += overlap * nc.x;
            dola->y += overlap * nc.y;

            bola->x += overlap * nc.x;
            bola->y += overlap * nc.y;


        }
    }
}


void calc_phys(){
    for (int i = 0; i < bolas_i; i++){
        Bola* b = &bolas[i];

        b->vy += GRAVIDADE;
        b->x += b->vx;
        b->y += b->vy;

        int h = S_HEIGHT-G_CONSTRAINT;

        hit_something(b);

        if (hitting_ground(b)){
            b->y = h-BOLA_SIZE;
            b->vy *= BOUNCE_LOSS;
            b->vx *= FRICT_LOSS;
            b->vy *= -1;
        }

        if (hitting_wall(b)){
            b->vx *= -1;
        }
        
    }
}



void draw_tela(){
    BeginDrawing();
    ClearBackground(WHITE);

    for (int i = 0; i < bolas_i; i++){
        DrawCircle(bolas[i].x, bolas[i].y, (float)bolas[i].size, bolas[i].cor);

    
        DrawLineEx((Vector2){bolas[i].x, bolas[i].y}, (Vector2){bolas[i].x+bolas[i].vx, bolas[i].y+bolas[i].vy}, 2, RED);

        char coords_buffer[50];
        snprintf(coords_buffer, 50, "(%.2f %.2f)", bolas[i].x, bolas[i].y);

        DrawText(coords_buffer, bolas[i].x, bolas[i].y, BOLA_SIZE, GRAY);
    }
    
    DrawText(fps_buf, 0, 0, 20, BLACK);
    //DrawLine(G_CONSTRAINT, G_CONSTRAINT, S_WIDTH-G_CONSTRAINT, G_CONSTRAINT, BLACK);
    DrawLine(G_CONSTRAINT, G_CONSTRAINT, G_CONSTRAINT, S_HEIGHT-G_CONSTRAINT, BLACK);
    DrawLine(S_WIDTH-G_CONSTRAINT, S_HEIGHT-G_CONSTRAINT, G_CONSTRAINT, S_HEIGHT-G_CONSTRAINT, BLACK);
    DrawLine(S_WIDTH-G_CONSTRAINT, S_HEIGHT-G_CONSTRAINT, S_WIDTH-G_CONSTRAINT, G_CONSTRAINT, BLACK);


    EndDrawing();
}





int main(){
    srand(time(NULL));

    bolas = malloc(MAX_BOLAS*sizeof(Bola));
    InitWindow(S_WIDTH, S_HEIGHT, "jogo doisberto");
    SetTargetFPS(TARGET_FPS);

    while(!WindowShouldClose()){
        update_mouse_pos();
        update_fps_buf();

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && mouse_released){
            create_bola(0);
            // for (int i = 0; i < 10; i++)create_bola(1);
            mouse_released = 0;
        }
        if (IsMouseButtonUp(MOUSE_BUTTON_LEFT) && !mouse_released) mouse_released = 1;

        if (IsKeyDown(KEY_R)) bolas_i = 0;


        if (++phys_frames_counter%simulate_phys_qtd == 0) {
            calc_phys();
            phys_frames_counter = 0;
        }

        draw_tela();
    }
    CloseWindow();

    printf("ok");

    return 0;
}