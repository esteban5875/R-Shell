#include "include/tests.h"

int main(void)
{
    int failed = 0;

    failed += run_lexer_tests();

    return failed == 0 ? 0 : 1;
}
