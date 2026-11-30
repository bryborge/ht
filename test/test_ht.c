#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "include/ht.h"

/* Create ------------------------------------------------------------------ */

static void test_create_returns_empty_ht(void **state) {
    (void)state;

    ht_t *table = ht_create(0);

    assert_null(table);
}

/* Runner ------------------------------------------------------------------ */

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_create_returns_empty_ht),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
