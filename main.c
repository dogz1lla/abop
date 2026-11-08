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
#define Y0            160
#define BRANCH_ANGLE  ((1.0 - 2.0/(N_SEGMENTS_PER_BRANCH+1)) * 180)
#define PHI           (BRANCH_ANGLE * DEG2RAD)  // in radians
#define FRACTAL_ORDER 1
#define L             (WINDOW_W - 2 * X0)


/* Split `s` into N_INNER_SEGMENTS children by replacing its middle part(s) with branches: regular
 * (N_SEGMENTS_PER_BRANCH+1)-gons built outward on a stem of 1/(2*N_BRANCHES+1) of `s`. Children
 * that fail to allocate are left NULL. */
void generate_segment(Segment* s) {
    float unit_length = 1.0/(2 * N_BRANCHES + 1);

    Vector2 unit = Vector2Scale(Vector2Subtract(s->end, s->start), unit_length);
    Vector2 neg_unit = Vector2Negate(unit);
    Vector2 pts[N_POINTS_PER_SEGMENT] = { 0 };
    // first and last are known right away
    pts[0]            = s->start;
    pts[N_POINTS_PER_SEGMENT - 1] = s->end;

    Vector2 current = s->start;
    for (int i=0; i<N_BRANCHES; i++) {
        int idx_i = i * (N_SEGMENTS_PER_BRANCH + 1) + 1;
        current = Vector2Add(current, unit);  // along the baseline
        pts[idx_i] = current;

        for (int j=1; j<N_SEGMENTS_PER_BRANCH + 1; j++) {
            float angle = j * (PI - PHI);
            int idx_j = idx_i + j;
            current = Vector2Add(current, Vector2Rotate(neg_unit, angle));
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

/* Recursively generate children of `s` down to `order` levels (0 = leave `s` unchanged). */
void split_segment(int order, Segment* s) {
    if (order == 0) return;
    generate_segment(s);
    for (int i=0; i<N_INNER_SEGMENTS; i++) {
        Segment* child = s->inner[i];
        if (child) split_segment(order - 1, child);
    }
}

/* Free `s` and all its descendants (children first). Safe on NULL. */
void free_segment(Segment* s) {
    if (!s) return; 
    for (int i=0; i<N_INNER_SEGMENTS; i++) {
        Segment* child = s->inner[i];
        if (child) free_segment(child);
    }
    free(s);
}

/* Draw the leaves of `s` as lines; a node with no children is a leaf. Safe on NULL. */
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

/* Build an equilateral triangle of side `l` with its top-left vertex at `v0`, as a closed loop of
 * 3 heap-allocated sides into zeroed `t`. Returns 1 on success, 0 on allocation failure (what was
 * allocated is still in `t`, so free_triangle() is safe to call). */
int init_triangle(float l, Vector2 v0, Triangle* t) {
    // base vector
    Vector2 v1 = {0, 0};
    Vector2 v2 = {l, 0};

    // 1st segment
    Vector2 v1_1 = Vector2Add(v0, v1);
    Vector2 v2_1 = Vector2Add(v0, v2);

    // 2nd segment
    Vector2 v1_2 = Vector2Add(v2_1, Vector2Rotate(v1, 120*DEG2RAD));
    Vector2 v2_2 = Vector2Add(v2_1, Vector2Rotate(v2, 120*DEG2RAD));

    // 3rd segment
    Vector2 v1_3 = Vector2Add(v2_2, Vector2Rotate(v1, -120*DEG2RAD));
    Vector2 v2_3 = Vector2Add(v2_2, Vector2Rotate(v2, -120*DEG2RAD));

    // combine the data together for iteration
    Vector2 pts[N_SIDES][2] = {
        { v1_1, v2_1 },
        { v1_2, v2_2 },
        { v1_3, v2_3 },
    };

    for (int i=0; i<N_SIDES; i++) {
        Segment* s = calloc(1, sizeof(Segment));
        t->sides[i] = s;
        if (!s) return 0;
        s->start = pts[i][0];
        s->end   = pts[i][1];
    }

    return 1;
}

/* Split every side of `t` to `fractal_order` levels. */
void fractalize_triangle(Triangle* t, int fractal_order) {
    for (int i=0; i<N_SIDES; i++) split_segment(fractal_order, t->sides[i]);
}

/* Draw all sides of `t`. Call between BeginDrawing() and EndDrawing(). */
void draw_triangle(Triangle* t) {
    for (int i=0; i<N_SIDES; i++) draw_segment(t->sides[i]);
}

/* Free all side trees of `t` (not `t` itself). Safe on a partly built or zeroed triangle. */
void free_triangle(Triangle* t) {
    for (int i=0; i<N_SIDES; i++) free_segment(t->sides[i]);
}

/* Build the snowflake once, draw it until the window is closed, then free it. */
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
