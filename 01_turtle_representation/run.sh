#!/bin/sh

cc main.c hash_map.c generator_parser.c -o main $(pkg-config --cflags --libs raylib) && ./main
