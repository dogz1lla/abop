#include "raylib.h"
#include "raymath.h"
#include "data_structures.h"
#include <stdlib.h>
#include <math.h>


/* window settings */
#define WINDOW_T "L-systems via turtle walk"
#define WINDOW_W 640
#define WINDOW_H 480


// /* quadratic Koch island */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F-F+F+FF-F-F+F"
// #define DELTA 90
// #define D (L / pow(4, FRACTAL_ORDER))

// /* another quadratic Koch island */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F+FF-FF-F-F+F+FF-F-F+F+FF+FF-F"
// #define DELTA 90
// #define D (L / pow(6, FRACTAL_ORDER))

// /* TODO: snowflake curve */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F"
// #define GENERATOR_STRING "F+F-F+F"
// #define DELTA 120
// #define D (L / pow(2, FRACTAL_ORDER))

// /* quadratic snowflake curve */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "-F"
// #define GENERATOR_STRING "F+F-F-F+F"
// #define DELTA 90
// #define D (L / pow(2.8, FRACTAL_ORDER))

// /* fig 1.9 (a) */
// #define X0 360
// #define Y0 360
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "FF-F-F-F-F-F+F"
// #define DELTA 90
// #define D (L / pow(3.8, FRACTAL_ORDER))

// /* fig 1.9 (b) */
// #define X0 200
// #define Y0 360
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "FF-F-F-F-FF"
// #define DELTA 90
// #define D (L / pow(3.6, FRACTAL_ORDER))

// /* fig 1.9 (c) */
// #define X0 360
// #define Y0 220
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 3
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "FF-F+F-F-FF"
// #define DELTA 90
// #define D (L / pow(3.6, FRACTAL_ORDER))

/* fig 1.9 (d) */
#define X0 200
#define Y0 400
#define L  (0.8 * WINDOW_W)
#define FRACTAL_ORDER 4
#define INITIATOR_STRING "F-F-F-F"
#define GENERATOR_STRING "FF-F--F-F"
#define DELTA 90
#define D (L / pow(3.3, FRACTAL_ORDER))

// /* fig 1.9 (e) */
// #define X0 500
// #define Y0 240
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 5
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F-FF--F-F"
// #define DELTA 90
// #define D (L / pow(2.5, FRACTAL_ORDER))

// /* fig 1.9 (f) */
// #define X0 200
// #define Y0 340
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F-F+F-F-F"
// #define DELTA 90
// #define D (L / pow(2.7, FRACTAL_ORDER))


void free_string(String* s){
    free(s->buffer);
}

int get_next_iteration_l(String current, String generator) {
    int n_f = 0;
    for (int i=0; i<current.l; i++){
        char current_char = current.buffer[i];
        if (current_char == 'F') n_f++;
    }
    return (current.l - n_f) + n_f * generator.l;
}

void iterate_str_representation(String* current, String* next, String generator){
    int counter = 0;
    for (int i=0; i<current->l; i++){
        char current_char = current->buffer[i];
        if (current_char == 'F'){
            for (int j=0; j<generator.l; j++){
                next->buffer[counter+j] = generator.buffer[j];
            }
            counter += generator.l;
        }
        else {
            next->buffer[counter] = current_char;
            counter++;
        }
    }
}

String* iterate_str_representation_recursively(String* current, String* next, String generator, int order){
    if (order == 0) return current;
    iterate_str_representation(current, next, generator);
    free_string(current);
    current = next;

    int n_f = 0;
    for (int i=0; i<current->l; i++){
        char current_char = current->buffer[i];
        if (current_char == 'F') n_f++;
    }

    int next_l = (current->l - n_f) + n_f * generator.l;
    char* next_buffer = malloc(next_l*sizeof(char));
    String* next_ = malloc(sizeof(String));
    next_->l = next_l;
    next_->buffer = next_buffer;
    return iterate_str_representation_recursively(current, next_, generator, order-1);
}

void draw_turtle_walk(String* walk, TurtleState* ts, float d, float delta){
    for (int i=0; i<walk->l; i++){
        char current_char = walk->buffer[i];
        if ((current_char == 'F') || (current_char == 'f')){
            Vector2 r_old = ts->r;
            Vector2 r_phi = { .x = cos(ts->phi*DEG2RAD), .y = sin(ts->phi*DEG2RAD) };
            Vector2 r_new = Vector2Add(r_old, Vector2Scale(r_phi, d));
            ts->r = r_new;
            if (current_char == 'F') DrawLineV(r_old, r_new, LIGHTGRAY);
        }
        else if (current_char == '+'){
            ts->phi = ts->phi + delta;
        }
        else if (current_char == '-'){
            ts->phi = ts->phi - delta;
        }

        // clip phi
        if (ts->phi >= 360) ts->phi = ts->phi - 360;
    }
}

int get_char_len(char* b){
    int l = 0;
    char c = b[l];
    while (c != '\0'){
        l++;
        c = b[l];
    }
    return l;
}

int main(void) {
    String generator = { .buffer = GENERATOR_STRING, .l = get_char_len(GENERATOR_STRING) };
    String* current = malloc(sizeof(String));
    current->l = get_char_len(INITIATOR_STRING);
    char* buffer = malloc(current->l*sizeof(char));
    for (int i=0; i<current->l; i++){
        buffer[i] = INITIATOR_STRING[i];
    }
    current->buffer = buffer;

    String* next = malloc(sizeof(String));
    next->l = get_next_iteration_l(*current, generator);

    char* next_buffer = malloc(next->l*sizeof(char));
    next->buffer = next_buffer;

    current = iterate_str_representation_recursively(current, next, generator, FRACTAL_ORDER);

    Vector2 v0   = { X0, Y0 };
    InitWindow(WINDOW_W, WINDOW_H, WINDOW_T);
    SetTargetFPS(30);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        TurtleState ts = { .r = v0, .phi = 0.0 };
        draw_turtle_walk(current, &ts, D, DELTA);
        EndDrawing();
    }
    CloseWindow();

    free_string(current);
    free(current);
    return 0;
}
