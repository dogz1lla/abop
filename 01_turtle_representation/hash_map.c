#include <stdlib.h>
#include <string.h>
#include "data_structures.h"


HashMap* init_hash_map(void) {
    HashMap* hm = calloc(1, sizeof(HashMap));
    return hm;
}

int get_hash(char* k) {
    int hash = 0;
    int i = 0;
    char c = k[i];
    while (c != '\0') {
        hash += (unsigned char)c;
        i++;
        c = k[i];
    }
    return hash % N_BUCKETS;
}

char* make_a_str_buffer_copy(char* k) {
    // own copies of k and v
    char* k_copy = malloc(sizeof(char)*(strlen(k)+1));
    if (!k_copy) return NULL;
    strcpy(k_copy, k);
    return k_copy;
}

void free_string_all(String* s){
    if (s) free(s->buffer);
    free(s);
}

String* make_a_string_copy(String* v) {
    String* v_copy = calloc(1, sizeof(String));
    if (!v_copy) return NULL;
    v_copy->l = v->l;
    char* buffer = malloc(sizeof(char)*(v->l+1));
    if (!buffer) {
        free(v_copy);
        return NULL;
    }
    v_copy->buffer = buffer;
    memcpy(v_copy->buffer, v->buffer, v->l);
    v_copy->buffer[v->l] = '\0';
    return v_copy;
}


void put_val(HashMap* hm, char* k, String* v) {
    int hash = get_hash(k);

    // allocate memory that might be needed right away
    char* k_copy = make_a_str_buffer_copy(k);
    String* v_copy = make_a_string_copy(v);
    LinkedList* new_node = calloc(1, sizeof(LinkedList));
    if ((!k_copy) || (!v_copy) || (!new_node)) {
        free(k_copy);
        free_string_all(v_copy);
        free(new_node);
        return;
    }

    LinkedList* ll = hm->buckets[hash];
    if (!ll) {
        new_node->k = k_copy;
        new_node->v = v_copy;
        hm->buckets[hash] = new_node;
    } else {
        LinkedList* prev = ll;
        while (ll) {
            if (strcmp(ll->k, k) == 0) {  // replace an existing kv
                String* v_old = ll->v;
                ll->v = v_copy;
                free(k_copy);
                free_string_all(v_old);
                free(new_node);
                return;
            }
            prev = ll;
            ll = ll->next;
        }
        new_node->k = k_copy;
        new_node->v = v_copy;
        prev->next = new_node;
    }
}

String* get_val(HashMap* hm, char* k) {
    int hash = get_hash(k);
    LinkedList* ll = hm->buckets[hash];
    while (ll) {
        if (strcmp(ll->k, k) == 0) return ll->v;
        ll = ll->next;
    }
    return NULL;
}

void free_linked_list(LinkedList* node) {
    if (!node) return;
    free(node->k);
    free_string_all(node->v);
    free_linked_list(node->next);
    free(node);
}

void free_hash_map(HashMap* hm) {
    if (!hm) return;
    for (int i=0; i<N_BUCKETS; i++) {
        LinkedList* node = hm->buckets[i];
        free_linked_list(node);
    }
    free(hm);
}
