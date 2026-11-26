#pragma once
#include <stdlib.h>
#include <string.h>
#include "data_structures.h"


HashMap* init_hash_map(void);
int get_hash(char* k);
void put_val(HashMap* hm, char* k, String* v);
String* get_val(HashMap* hm, char* k);
char* make_a_str_buffer_copy(char* k);
String* make_a_string_copy(String* v);
void free_string_all(String* s);
void free_linked_list(LinkedList* node);
void free_hash_map(HashMap* hm);
