#pragma once
#include "raylib.h"


typedef struct {
    char* buffer;
    int l;
} String;


typedef struct {
    Vector2 r;
    float phi;
} TurtleState;
