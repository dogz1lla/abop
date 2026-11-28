#include "raylib.h"
#include "raymath.h"
#include "data_structures.h"
#include "hash_map.h"
#include "generator_parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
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
// #define GENERATOR_STRING "F:F-F+F+FF-F-F+F;"
// #define DELTA 90
// #define D (L / pow(4, FRACTAL_ORDER))

// /* another quadratic Koch island */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:F+FF-FF-F-F+F+FF-F-F+F+FF+FF-F;"
// #define DELTA 90
// #define D (L / pow(6, FRACTAL_ORDER))

// /* TODO: snowflake curve */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F"
// #define GENERATOR_STRING "F:F+F-F+F;"
// #define DELTA 120
// #define D (L / pow(2, FRACTAL_ORDER))

// /* quadratic snowflake curve */
// #define X0            200
// #define Y0            360
// #define L             (WINDOW_W - 2 * X0)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "-F"
// #define GENERATOR_STRING "F:F+F-F-F+F;"
// #define DELTA 90
// #define D (L / pow(2.8, FRACTAL_ORDER))

// /* fig 1.8 */
// #define X0 200
// #define Y0 140
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 2
// #define INITIATOR_STRING "F+F+F+F"
// #define GENERATOR_STRING "F:F+f-FF+F+FF+Ff+FF-f+FF-F-FF-Ff-FFF;f:ffffff;"
// #define DELTA 90
// #define D (L / pow(10, FRACTAL_ORDER))

// /* fig 1.9 (a) */
// #define X0 360
// #define Y0 360
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:FF-F-F-F-F-F+F;"
// #define DELTA 90
// #define D (L / pow(3.8, FRACTAL_ORDER))

// /* fig 1.9 (b) */
// #define X0 200
// #define Y0 360
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:FF-F-F-F-FF;"
// #define DELTA 90
// #define D (L / pow(3.6, FRACTAL_ORDER))

// /* fig 1.9 (c) */
// #define X0 360
// #define Y0 220
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 3
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:FF-F+F-F-FF;"
// #define DELTA 90
// #define D (L / pow(3.6, FRACTAL_ORDER))

// /* fig 1.9 (d) */
// #define X0 200
// #define Y0 400
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:FF-F--F-F;"
// #define DELTA 90
// #define D (L / pow(3.3, FRACTAL_ORDER))

// /* fig 1.9 (e) */
// #define X0 500
// #define Y0 240
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 5
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:F-FF--F-F;"
// #define DELTA 90
// #define D (L / pow(2.5, FRACTAL_ORDER))

// /* fig 1.9 (f) */
// #define X0 200
// #define Y0 340
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F-F-F-F"
// #define GENERATOR_STRING "F:F-F+F-F-F;"
// #define DELTA 90
// #define D (L / pow(2.7, FRACTAL_ORDER))

// /* fig 1.10 (a) */
// #define X0 200
// #define Y0 120
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 10
// #define INITIATOR_STRING "F"
// #define GENERATOR_STRING "F:F+G+;G:-F-G;"
// #define DELTA 90
// #define D (L / pow(1.5, FRACTAL_ORDER))

// /* fig 1.10 (b) */
// #define X0 140
// #define Y0 100
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 6
// #define INITIATOR_STRING "F"
// #define GENERATOR_STRING "F:G-F-G;G:F+G+F;"
// #define DELTA 60
// #define D (L / pow(2.1, FRACTAL_ORDER))

// /* fig 1.11 (a) */
// #define X0 380
// #define Y0 60
// #define L  (0.8 * WINDOW_W)
// #define FRACTAL_ORDER 4
// #define INITIATOR_STRING "F"
// #define GENERATOR_STRING "F:F+G++G-F--FF-G+;G:-F+GG++G+F--F-G;"
// #define DELTA 60
// #define D (L / pow(3.0, FRACTAL_ORDER))

/* fig 1.11 (b) */
#define X0 150
#define Y0 420
#define L  (0.8 * WINDOW_W)
#define FRACTAL_ORDER 2
#define INITIATOR_STRING "-G"
#define GENERATOR_STRING "F:FF-G-G+F+F-G-GF+G+FFG-F+G+FF+G-FG-G-F+F+GG-;G:+FF-G-G+F+FG+F-GG-F-G+FGG-F-GF+F+G-G-F+F+GG;"
#define DELTA 90
#define D (L / pow(6.0, FRACTAL_ORDER))


int get_next_iteration_l(String* current, HashMap* generator_map) {
    int l = 0;
    for (int i=0; i<current->l; i++){
        char current_char = current->buffer[i];
        if ((current_char == '+') || (current_char == '-')) {
            l++;
        } else {
            char k[2] = { current_char, '\0' };
            String* v = get_val(generator_map, k);
            if (!v) {
                printf("ERROR: value for key %c not found\n", current_char);
                return -1;
            }
            l += v->l;
        }
    }
    return l;
}

void iterate_str_representation(String* current, String* next, HashMap* generator_map){
    int counter = 0;
    for (int i=0; i<current->l; i++){
        char current_char = current->buffer[i];
        if ((current_char == '+') || (current_char == '-')) {
            next->buffer[counter] = current_char;
            counter++;
        } else {
            char k[2] = { current_char, '\0' };
            String* v = get_val(generator_map, k);
            if (!v) {
                printf("ERROR: value for key %c not found\n", current_char);
                return;
            }
            for (int j=0; j<v->l; j++){
                next->buffer[counter+j] = v->buffer[j];
            }
            counter += v->l;
        }
    }
    next->buffer[counter] = '\0';
}

String* iterate_str_representation_recursively(String* current, HashMap* generator_map, int order){
    if (!current)   return current;
    if (order == 0) return current;
    int next_l = get_next_iteration_l(current, generator_map);
    if (next_l < 0) {
        free_string_all(current);
        return NULL;
    }
    String* next = malloc(sizeof(String));
    if (!next) {
        free_string_all(current);
        return NULL;
    }
    char* next_buffer = malloc((next_l+1)*sizeof(char));
    if (!next_buffer) {
        free(next);
        free_string_all(current);
        return NULL;
    }
    next->l = next_l;
    next->buffer = next_buffer;
    iterate_str_representation(current, next, generator_map);
    free_string_all(current);
    current = next;
    return iterate_str_representation_recursively(current, generator_map, order-1);
}

void draw_turtle_walk(String* walk, TurtleState* ts, float d, float delta){
    for (int i=0; i<walk->l; i++){
        char current_char = walk->buffer[i];
        if (current_char == '+') {
            ts->phi = ts->phi + delta;
        }
        else if (current_char == '-'){
            ts->phi = ts->phi - delta;
        } else {
            Vector2 r_old = ts->r;
            Vector2 r_phi = { .x = cos(ts->phi*DEG2RAD), .y = sin(ts->phi*DEG2RAD) };
            Vector2 r_new = Vector2Add(r_old, Vector2Scale(r_phi, d));
            ts->r = r_new;
            if (current_char != 'f') DrawLineV(r_old, r_new, LIGHTGRAY);
        }
        // clip phi
        if (ts->phi >= 360) ts->phi = ts->phi - 360;
    }
}

int main(void) {
    HashMap* generator_map = init_hash_map();
    if (!parse_generator_map(GENERATOR_STRING, generator_map)) {
        free_hash_map(generator_map);
        return 1;
    }

    String* current = malloc(sizeof(String));
    if (!current) {
        free_hash_map(generator_map);
        return 1;
    }
    current->l = strlen(INITIATOR_STRING);
    char* buffer = malloc((current->l+1)*sizeof(char));
    if (!buffer) {
        free_hash_map(generator_map);
        free(current);
        return 1;
    }
    memcpy(buffer, INITIATOR_STRING, current->l+1);
    current->buffer = buffer;
    current = iterate_str_representation_recursively(current, generator_map, FRACTAL_ORDER);
    if (!current) {
        printf("ERROR: string iteration failed\n");
        free_hash_map(generator_map);
        return 1;
    }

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

    free_string_all(current);
    free_hash_map(generator_map);
    return 0;
}
