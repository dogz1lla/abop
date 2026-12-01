#!/bin/sh

cc -I../common main.c ../common/hash_map.c ../common/generator_parser.c -o main $(pkg-config --cflags --libs raylib) && ./main
