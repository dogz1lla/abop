#pragma once
#include "raylib.h"


#define N_BUCKETS 100

typedef struct {
    char* buffer;
    int l; // length not including the null terminator
} String;


typedef struct {
    Vector2 r;
    float phi;
} TurtleState;


typedef struct LinkedList LinkedList;

struct LinkedList {
    char* k;
    String* v;
    LinkedList* next;
};


typedef struct HashMap HashMap;

struct HashMap {
    LinkedList* buckets[N_BUCKETS];
};
