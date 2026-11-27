#include <stdio.h>
#include <string.h>
#include "data_structures.h"
#include "hash_map.h"
#include "generator_parser.h"


// assuming that the keys are always one char long.
// Example: "F:G-F+F-;G:F-;"
int parse_generator_map(char* generator, HashMap* generator_map){
    if (!generator) {
        printf("%s\n", "ERROR: generator is NULL");
        return 0;
    }
    if (!generator_map) {
        printf("%s\n", "ERROR: generator_map is NULL");
        return 0;
    }
    if ((generator[0] == ';') || (generator[0] == ':')) {
        printf("%s %s\n", "ERROR: Invalid first char in generator string:", generator);
        return 0;
    }
    char* current = generator;
    char* start = strchr(current, ':');
    while (start) {
        if (start != (current + 1)) {
            printf("%s %s\n", "ERROR: len(key)!=1 detected", generator);
            return 0;
        }
        char* end = strchr(start, ';');
        if (!end) {
            printf("%s %s\n", "ERROR: each ':' needs to be closed by ';'", generator);
            return 0;
        }
        char k[2] = { *(start - 1), '\0' };
        String v = { .buffer = (start+1), .l = end - start - 1 };
        put_val(generator_map, k, &v);
        current = end + 1;
        start = strchr(current, ':');
    }
    return 1;
}
