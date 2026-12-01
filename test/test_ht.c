#include <setjmp.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <cmocka.h>

#include "include/ht.h"

/* Create ------------------------------------------------------------------ */

static void test_create_w_zero_buckets_returns_null(void **state) {
    (void)state;

    ht_t *table = ht_create(0);

    assert_null(table);
}

static void test_create_w_buckets_returns_ht(void **state) {
    (void)state;

    ht_t *table = ht_create(10);

    assert_non_null(table);

    ht_destroy(table);
}

/* Insert ------------------------------------------------------------------ */

static void test_insert_w_null_table_returns_error(void **state) {
    (void)state;

    ht_t *table = ht_create(0);

    assert_int_equal(ht_insert(table, 1), -1);

    ht_destroy(table);
}

static void test_insert_w_new_key_returns_success(void **state) {
    (void)state;

    ht_t *table = ht_create(1);

    assert_int_equal(ht_insert(table, 1), 0);

    ht_destroy(table);
}

static void test_insert_w_new_key_sets_count_to_one(void **state) {
    (void)state;

    ht_t *table = ht_create(1);
    ht_insert(table, 1);

    assert_int_equal(ht_count(table, 1), 1);

    ht_destroy(table);
}

/* Destroy ----------------------------------------------------------------- */

static void test_destroy_w_no_buckets_does_not_crash(void **state) {
    (void)state;

    ht_t *table = ht_create(0);
    ht_destroy(table);

    assert_true(true);
}

static void test_destroy_w_buckets_does_not_crash(void **state) {
    (void)state;

    ht_t *table = ht_create(10);
    ht_destroy(table);

    assert_true(true);
}

/* Size and Count ---------------------------------------------------------- */

/* Runner ------------------------------------------------------------------ */

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_w_zero_buckets_returns_null),
        cmocka_unit_test(test_create_w_buckets_returns_ht),
        cmocka_unit_test(test_insert_w_null_table_returns_error),
        cmocka_unit_test(test_insert_w_new_key_returns_success),
        cmocka_unit_test(test_insert_w_new_key_sets_count_to_one),
        cmocka_unit_test(test_destroy_w_no_buckets_does_not_crash),
        cmocka_unit_test(test_destroy_w_buckets_does_not_crash),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
