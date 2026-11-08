#pragma once
#include "raylib.h"

#define N_SIDES 3
#define N_BRANCHES 2
#define N_SEGMENTS_PER_BRANCH 2
#define N_INNER_SEGMENTS ((N_SEGMENTS_PER_BRANCH + 1) * N_BRANCHES + 1)
#define N_POINTS_PER_SEGMENT (N_INNER_SEGMENTS + 1)


typedef struct Segment Segment;

struct Segment {
    Vector2 start;
    Vector2 end;
    Segment* inner[N_INNER_SEGMENTS];
};

typedef struct {
    Segment* sides[N_SIDES];
    int rotation_directions[N_SIDES];
} Triangle;
