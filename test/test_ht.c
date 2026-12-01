#include <setjmp.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <limits.h>
#include <cmocka.h>

#include "include/ht.h"

/* Fixtures ---------------------------------------------------------------- */

static int setup_1_bucket(void **state) {
    *state = ht_create(1);
    return *state == NULL ? -1 : 0;
}

static int setup_10_buckets(void **state) {
    *state = ht_create(10);
    return *state == NULL ? -1 : 0;
}

static int teardown_table(void **state) {
    ht_destroy(*state);
    return 0;
}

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

    assert_int_equal(ht_insert(NULL, 1), -1);
}

static void test_insert_w_new_key_returns_success(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 1), 0);
}

static void test_insert_w_new_key_sets_count_to_one(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 1), 0);

    assert_int_equal(ht_count(table, 1), 1);
}

static void test_insert_w_new_key_increments_num_keys(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_num_keys(table), 0);

    assert_int_equal(ht_insert(table, 1), 0);

    assert_int_equal(ht_num_keys(table), 1);
}

static void test_insert_w_existing_key_increments_count(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 1), 0);
    assert_int_equal(ht_insert(table, 1), 0);
    assert_int_equal(ht_insert(table, 1), 0);

    assert_int_equal(ht_count(table, 1), 3);
}

static void test_insert_w_existing_key_does_not_change_num_keys(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 1), 0);
    assert_int_equal(ht_insert(table, 1), 0);

    assert_int_equal(ht_num_keys(table), 1);
}

static void test_insert_w_colliding_keys_counts_each_separately(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 3), 0);
    assert_int_equal(ht_insert(table, 13), 0);
    assert_int_equal(ht_insert(table, 3), 0);

    assert_int_equal(ht_count(table, 3), 2);
    assert_int_equal(ht_count(table, 13), 1);
    assert_int_equal(ht_num_keys(table), 2);
}

static void test_insert_w_one_bucket_keeps_all_keys(void **state) {
    ht_t *table = *state;

    for (int key = 0; key < 5; key++) {
        assert_int_equal(ht_insert(table, key), 0);
    }

    for (int key = 0; key < 5; key++) {
        assert_int_equal(ht_count(table, key), 1);
    }

    assert_int_equal(ht_num_keys(table), 5);
}

static void test_insert_w_negative_key_counts_correctly(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, -1), 0);
    assert_int_equal(ht_insert(table, INT_MIN), 0);
    assert_int_equal(ht_insert(table, INT_MIN), 0);

    assert_int_equal(ht_count(table, -1), 1);
    assert_int_equal(ht_count(table, INT_MIN), 2);
    assert_int_equal(ht_num_keys(table), 2);
}

static void test_insert_w_key_zero_counts_correctly(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 0), 0);

    assert_int_equal(ht_count(table, 0), 1);
}

/* Destroy ----------------------------------------------------------------- */

static void test_destroy_w_null_table_does_not_crash(void **state) {
    (void)state;

    ht_t *table = ht_create(0);
    ht_destroy(table);

    assert_true(true);
}

static void test_destroy_w_populated_table_frees_entries(void **state) {
    (void)state;

    ht_t *table = ht_create(10);
    assert_non_null(table);
    assert_int_equal(ht_insert(table, 3), 0);
    assert_int_equal(ht_insert(table, 13), 0);
    assert_int_equal(ht_insert(table, 23), 0);
    assert_int_equal(ht_insert(table, 5), 0);

    ht_destroy(table);
}

/* Num Keys and Count ------------------------------------------------------ */

static void test_num_keys_w_null_table_returns_zero(void **state) {
    (void)state;

    assert_int_equal(ht_num_keys(NULL), 0);
}

static void test_num_keys_w_empty_table_returns_zero(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_num_keys(table), 0);
}

static void test_count_w_null_table_returns_zero(void **state) {
    (void)state;

    assert_int_equal(ht_count(NULL, 1), 0);
}

static void test_count_w_absent_key_returns_zero(void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_count(table, 1), 0);
}

static void test_count_w_absent_key_in_occupied_bucket_returns_zero(
    void **state) {
    ht_t *table = *state;

    assert_int_equal(ht_insert(table, 3), 0);

    assert_int_equal(ht_count(table, 13), 0);
}

/* Runner ------------------------------------------------------------------ */

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_w_zero_buckets_returns_null),
        cmocka_unit_test(test_create_w_buckets_returns_ht),
        cmocka_unit_test(test_insert_w_null_table_returns_error),
        cmocka_unit_test_setup_teardown(
            test_insert_w_new_key_returns_success,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_new_key_sets_count_to_one,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_new_key_increments_num_keys,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_existing_key_increments_count,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_existing_key_does_not_change_num_keys,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_colliding_keys_counts_each_separately,
            setup_10_buckets, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_one_bucket_keeps_all_keys,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_negative_key_counts_correctly,
            setup_10_buckets, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_insert_w_key_zero_counts_correctly,
            setup_10_buckets, teardown_table),
        cmocka_unit_test(test_destroy_w_null_table_does_not_crash),
        cmocka_unit_test(test_destroy_w_populated_table_frees_entries),
        cmocka_unit_test(test_num_keys_w_null_table_returns_zero),
        cmocka_unit_test_setup_teardown(
            test_num_keys_w_empty_table_returns_zero,
            setup_1_bucket, teardown_table),
        cmocka_unit_test(test_count_w_null_table_returns_zero),
        cmocka_unit_test_setup_teardown(
            test_count_w_absent_key_returns_zero,
            setup_1_bucket, teardown_table),
        cmocka_unit_test_setup_teardown(
            test_count_w_absent_key_in_occupied_bucket_returns_zero,
            setup_10_buckets, teardown_table),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
