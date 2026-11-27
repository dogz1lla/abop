#pragma once
#include "data_structures.h"
#include "hash_map.h"


// Parses a generator string like "F:G-F+F-;G:F-;" into generator_map.
// Returns 1 on success and 0 on invalid input.
int parse_generator_map(char* generator, HashMap* generator_map);
