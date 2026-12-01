// NOTE: LLM
// make sure asserts are never compiled out in the test build
#undef NDEBUG

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "data_structures.h"
#include "hash_map.h"


/*
 * Keys are hashed by the sum of their characters modulo N_BUCKETS (100), so:
 *   "ab", "ba" and "xK" all sum to 195 -> bucket 95 (they collide)
 *   "none" sums to 432                 -> bucket 32 (empty in these tests)
 */


/* build a String view over a C string literal (no allocation) */
static String make_string(char* s) {
    String str = { .buffer = s, .l = (int)strlen(s) };
    return str;
}

/* assert that the map holds exactly `expected` under key `k` */
static void assert_val(HashMap* hm, char* k, char* expected) {
    String* val = get_val(hm, k);
    assert(val != NULL);
    assert(val->l == (int)strlen(expected));
    assert(memcmp(val->buffer, expected, val->l) == 0);
    assert(val->buffer[val->l] == '\0');  // buffers are null-terminated
}


static void test_put_get_single(void) {
    HashMap* hm = init_hash_map();
    assert(hm != NULL);

    String v = make_string("F-F-F-F");
    put_val(hm, "test", &v);
    assert_val(hm, "test", "F-F-F-F");

    free_hash_map(hm);
}

static void test_replace_single(void) {
    HashMap* hm = init_hash_map();

    String v1 = make_string("first");
    String v2 = make_string("second, longer");
    put_val(hm, "test", &v1);
    put_val(hm, "test", &v2);
    assert_val(hm, "test", "second, longer");

    free_hash_map(hm);
}

static void test_collision_chain(void) {
    HashMap* hm = init_hash_map();

    String a = make_string("value-ab");
    String b = make_string("value-ba");
    put_val(hm, "ab", &a);
    put_val(hm, "ba", &b);

    assert_val(hm, "ab", "value-ab");
    assert_val(hm, "ba", "value-ba");

    free_hash_map(hm);
}

static void test_replace_second_in_chain(void) {
    HashMap* hm = init_hash_map();

    String a = make_string("value-ab");
    String b = make_string("value-ba");
    String b2 = make_string("value-ba-2");
    put_val(hm, "ab", &a);
    put_val(hm, "ba", &b);
    put_val(hm, "ba", &b2);

    assert_val(hm, "ba", "value-ba-2");
    assert_val(hm, "ab", "value-ab");  // the first node is untouched

    free_hash_map(hm);
}

static void test_replace_first_in_chain(void) {
    HashMap* hm = init_hash_map();

    String a = make_string("value-ab");
    String b = make_string("value-ba");
    String a2 = make_string("value-ab-2");
    put_val(hm, "ab", &a);
    put_val(hm, "ba", &b);
    put_val(hm, "ab", &a2);

    assert_val(hm, "ab", "value-ab-2");
    assert_val(hm, "ba", "value-ba");  // the second node is untouched

    free_hash_map(hm);
}

static void test_three_in_chain(void) {
    HashMap* hm = init_hash_map();

    String a = make_string("value-ab");
    String b = make_string("value-ba");
    String c = make_string("value-xK");
    put_val(hm, "ab", &a);
    put_val(hm, "ba", &b);
    put_val(hm, "xK", &c);

    assert_val(hm, "ab", "value-ab");
    assert_val(hm, "ba", "value-ba");
    assert_val(hm, "xK", "value-xK");

    free_hash_map(hm);
}

static void test_miss_in_empty_bucket(void) {
    HashMap* hm = init_hash_map();

    assert(get_val(hm, "none") == NULL);

    free_hash_map(hm);
}

static void test_miss_in_populated_chain(void) {
    HashMap* hm = init_hash_map();

    String a = make_string("value-ab");
    String b = make_string("value-ba");
    put_val(hm, "ab", &a);
    put_val(hm, "ba", &b);

    // "xK" hashes into the same bucket as "ab" and "ba" but was never stored
    assert(get_val(hm, "xK") == NULL);

    free_hash_map(hm);
}

static void test_map_owns_copies(void) {
    HashMap* hm = init_hash_map();

    char key[] = "key";
    char text[] = "original";
    String v = make_string(text);
    put_val(hm, key, &v);

    // clobber the caller's buffers: the map must not be affected
    memcpy(text, "XXXXXXXX", 8);
    memcpy(key, "yyy", 3);

    assert_val(hm, "key", "original");
    assert(get_val(hm, "yyy") == NULL);

    free_hash_map(hm);
}

static void test_free_null(void) {
    free_hash_map(NULL);
    free_string_all(NULL);
}


int main(void) {
    test_put_get_single();
    test_replace_single();
    test_collision_chain();
    test_replace_second_in_chain();
    test_replace_first_in_chain();
    test_three_in_chain();
    test_miss_in_empty_bucket();
    test_miss_in_populated_chain();
    test_map_owns_copies();
    test_free_null();

    printf("all hash map tests passed\n");
    return 0;
}
