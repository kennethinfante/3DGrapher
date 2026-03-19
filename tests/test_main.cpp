#include "test_common.h"

int tests_run = 0;
int tests_failed = 0;

void run_math3d_tests();
void run_evald_tests();
void run_clip_tests();
void run_ftoa_tests();

int main()
{
    printf("=== 3DGrapherKen Host Tests ===\n\n");

    printf("[math3d]\n");
    run_math3d_tests();

    printf("[evald]\n");
    run_evald_tests();

    printf("[clip]\n");
    run_clip_tests();

    printf("[ftoa]\n");
    run_ftoa_tests();

    printf("\n%d tests run, %d failed\n", tests_run, tests_failed);
    return tests_failed > 0 ? 1 : 0;
}
