#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#include <cstdio>
#include <cmath>
#include <cstdlib>

extern int tests_run;
extern int tests_failed;

#define ASSERT(expr) do { \
    tests_run++; \
    if (!(expr)) { \
        printf("  FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
        tests_failed++; \
    } \
} while(0)

#define ASSERT_FLOAT_EQ(a, b, eps) do { \
    tests_run++; \
    if (fabs((double)(a) - (double)(b)) > (double)(eps)) { \
        printf("  FAIL: %s:%d: %.6f != %.6f (eps=%.6f)\n", __FILE__, __LINE__, \
               (double)(a), (double)(b), (double)(eps)); \
        tests_failed++; \
    } \
} while(0)

#define TEST(name) static void name()
#define RUN_TEST(name) do { printf("  %s...", #name); name(); printf(" ok\n"); } while(0)

#endif
