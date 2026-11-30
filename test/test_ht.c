#include <setjmp.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <cmocka.h>

#include "include/ht.h"

/* Create ------------------------------------------------------------------ */

static void test_create_w_no_buckets_returns_empty_ht(void **state) {
    (void)state;

    ht_t *table = ht_create(0);

    assert_null(table);
}

static void test_create_w_buckets_returns_ht_w_buckets(void **state) {
    (void)state;

    ht_t *table = ht_create(10);

    assert_non_null(table);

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

/* Runner ------------------------------------------------------------------ */

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_w_no_buckets_returns_empty_ht),
        cmocka_unit_test(test_create_w_buckets_returns_ht_w_buckets),
        cmocka_unit_test(test_destroy_w_no_buckets_does_not_crash),
        cmocka_unit_test(test_destroy_w_buckets_does_not_crash),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
