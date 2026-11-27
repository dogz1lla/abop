// make sure asserts are never compiled out in the test build
#undef NDEBUG

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "data_structures.h"
#include "hash_map.h"
#include "generator_parser.h"


/* assert that the map holds exactly `expected` under key `k` */
static void assert_val(HashMap* hm, char* k, char* expected) {
    String* val = get_val(hm, k);
    assert(val != NULL);
    assert(val->l == (int)strlen(expected));
    assert(memcmp(val->buffer, expected, val->l) == 0);
    assert(val->buffer[val->l] == '\0');  // buffers are null-terminated
}

/* parse `generator` into a fresh map and return the result code.
 * The caller gets the map through `out` and must free it. */
static int parse(char* generator, HashMap** out) {
    *out = init_hash_map();
    assert(*out != NULL);
    return parse_generator_map(generator, *out);
}


static void test_single_entry(void) {
    HashMap* hm;
    assert(parse("F:FF-F--F-F;", &hm) == 1);
    assert_val(hm, "F", "FF-F--F-F");
    free_hash_map(hm);
}

static void test_multiple_entries(void) {
    HashMap* hm;
    assert(parse("F:G-F+F-;G:F-;", &hm) == 1);
    assert_val(hm, "F", "G-F+F-");
    assert_val(hm, "G", "F-");
    assert(get_val(hm, "X") == NULL);  // never defined
    free_hash_map(hm);
}

static void test_empty_value(void) {
    HashMap* hm;
    assert(parse("F:FF-F--F-F;f:;", &hm) == 1);
    assert_val(hm, "F", "FF-F--F-F");
    assert_val(hm, "f", "");
    free_hash_map(hm);
}

static void test_duplicate_key_last_wins(void) {
    HashMap* hm;
    assert(parse("F:first;F:second;", &hm) == 1);
    assert_val(hm, "F", "second");
    free_hash_map(hm);
}

static void test_null_generator(void) {
    HashMap* hm = init_hash_map();
    assert(parse_generator_map(NULL, hm) == 0);
    free_hash_map(hm);
}

static void test_null_map(void) {
    assert(parse_generator_map("F:x;", NULL) == 0);
}

static void test_invalid_first_char(void) {
    HashMap* hm;
    assert(parse(":x;", &hm) == 0);
    free_hash_map(hm);
    assert(parse(";F:x;", &hm) == 0);
    free_hash_map(hm);
}

static void test_key_too_long(void) {
    HashMap* hm;
    assert(parse("ab:x;", &hm) == 0);
    free_hash_map(hm);
    assert(parse("F:x;ab:y;", &hm) == 0);
    free_hash_map(hm);
}

static void test_stray_separator_before_key(void) {
    HashMap* hm;
    assert(parse("F;G:x;", &hm) == 0);
    free_hash_map(hm);
}

static void test_missing_terminator(void) {
    HashMap* hm;
    assert(parse("F:x", &hm) == 0);
    free_hash_map(hm);
    assert(parse("F:x;G:y", &hm) == 0);
    free_hash_map(hm);
}


int main(void) {
    test_single_entry();
    test_multiple_entries();
    test_empty_value();
    test_duplicate_key_last_wins();
    test_null_generator();
    test_null_map();
    test_invalid_first_char();
    test_key_too_long();
    test_stray_separator_before_key();
    test_missing_terminator();

    printf("all generator parser tests passed\n");
    return 0;
}
