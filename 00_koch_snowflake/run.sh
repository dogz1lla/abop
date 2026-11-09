#!/bin/sh

cc main.c -o main $(pkg-config --cflags --libs raylib) && ./main
