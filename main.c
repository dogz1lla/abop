#include "raylib.h"
#include "raymath.h"
#include "segment.h"
#include <stdlib.h>


/* window settings */
#define WINDOW_T "fractal snowflake"
#define WINDOW_W 640
#define WINDOW_H 480

/* snowflake position and dimensions/shape on the screen */
#define X0            200
#define Y0            320
#define POKE_ANGLE    (180.0/(N_SEGMENTS_PER_BRANCH + 1))
#define PHI           (POKE_ANGLE * DEG2RAD)  // branching angle in radians
#define FRACTAL_ORDER 2
#define L             (WINDOW_W - 2 * X0)


void generate_segment(Segment* s, int positive_rotation) {
    float unit_length = 1.0/(2 * N_BRANCHES + 1);

    Vector2 unit = Vector2Scale(Vector2Subtract(s->end, s->start), unit_length);
    Vector2 pts[N_POINTS_PER_SEGMENT] = { 0 };
    // first and last are known right away
    pts[0]            = s->start;
    pts[N_POINTS_PER_SEGMENT - 1] = s->end;

    Vector2 current = s->start;
    for (int i=0; i<N_BRANCHES; i++) {
        int idx_i = i * (N_SEGMENTS_PER_BRANCH + 1) + 1;
        current = Vector2Add(current, Vector2Rotate(unit, 0));
        pts[idx_i] = current;

        for (int j=1; j<N_SEGMENTS_PER_BRANCH + 1; j++) {
            // "returning" back to parent segment or away from it
            int ret = (j <= N_SEGMENTS_PER_BRANCH / 2) ? -1 : +1;
            float rot = ret * positive_rotation * PHI;
            int idx_j = idx_i + j;
            current = Vector2Add(current, Vector2Rotate(unit, rot));
            pts[idx_j] = current;
        }
    }

    for (int i=0; i<N_POINTS_PER_SEGMENT - 1; i++) {
        Segment* child = calloc(1, sizeof(Segment));
        if (!child) continue;  // child allocation fail doesnt prevent the others from allocation
        child->start = pts[i];
        child->end = pts[i+1];
        s->inner[i] = child;
    }
}

void split_segment(int order, Segment* s, int positive_rotation) {
    if (order == 0) return;
    generate_segment(s, positive_rotation);
    for (int i=0; i<N_INNER_SEGMENTS; i++) {
        Segment* child = s->inner[i];
        if (child) split_segment(order - 1, child, positive_rotation);
    }
}

void free_segment(Segment* s) {
    if (!s) return; 
    for (int i=0; i<N_INNER_SEGMENTS; i++) {
        Segment* child = s->inner[i];
        if (child) free_segment(child);
    }
    free(s);
}

void draw_segment(Segment* s) {
    if (!s) return;

    int null_children_count = 0;
    for (int i=0; i<N_INNER_SEGMENTS; i++) {
        Segment* child = s->inner[i];
        if (!child) null_children_count++;
    }

    if (null_children_count == N_INNER_SEGMENTS) {
        DrawLineV(s->start, s->end, LIGHTGRAY);
        return;
    }
    for (int i=0; i<N_INNER_SEGMENTS; i++) {
        draw_segment(s->inner[i]);
    }
}

/* Define the initial triangle */
int init_triangle(float l, Vector2 v0, Triangle* t) {
    // base vector
    Vector2 v1 = {0, 0};
    Vector2 v2 = {l, 0};

    // 1st segment
    Vector2 v1_1 = Vector2Add(v0, v1);
    Vector2 v2_1 = Vector2Add(v0, v2);

    // 2nd segment
    Vector2 v1_2 = Vector2Add(v0, Vector2Rotate(v1, -60*DEG2RAD));
    Vector2 v2_2 = Vector2Add(v0, Vector2Rotate(v2, -60*DEG2RAD));

    // 3rd segment
    Vector2 v1_3 = Vector2Add(v2_2, Vector2Rotate(v1, +60*DEG2RAD));
    Vector2 v2_3 = Vector2Add(v2_2, Vector2Rotate(v2, +60*DEG2RAD));

    // this controls which direction relative to the side's vector direction the spikes are
    int rotation_directions[N_SIDES] = { -1, +1, +1 };
    // combine the data together for iteration
    Vector2 pts[N_SIDES][2] = {
        { v1_1, v2_1 },
        { v1_2, v2_2 },
        { v1_3, v2_3 },
    };

    for (int i=0; i<N_SIDES; i++) {
        Segment* s = calloc(1, sizeof(Segment));
        t->sides[i] = s;
        t->rotation_directions[i] = rotation_directions[i];
        if (!s) return 0;
        s->start = pts[i][0];
        s->end   = pts[i][1];
    }

    return 1;
}

void fractalize_triangle(Triangle* t, int fractal_order) {
    for (int i=0; i<N_SIDES; i++) split_segment(fractal_order, t->sides[i], t->rotation_directions[i]);
}

void draw_triangle(Triangle* t) {
    for (int i=0; i<N_SIDES; i++) draw_segment(t->sides[i]);
}

void free_triangle(Triangle* t) {
    for (int i=0; i<N_SIDES; i++) free_segment(t->sides[i]);
}

int main(void) {
    Vector2 v0   = {X0, Y0};
    Triangle t  = { 0 };
    if (!init_triangle(L, v0, &t)) {
        free_triangle(&t);
        return 1;
    }
    fractalize_triangle(&t, FRACTAL_ORDER);

    InitWindow(WINDOW_W, WINDOW_H, WINDOW_T);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        draw_triangle(&t);
        EndDrawing();
    }
    CloseWindow();
    free_triangle(&t);

    return 0;
}
