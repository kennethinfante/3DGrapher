#include "test_common.h"
#include "ftoa.h"

TEST(ftoa_zero)
{
    char buf[20];
    ftoa(buf, 0.0f);
    ASSERT_STR_EQ(buf, "0.0");
}

TEST(ftoa_positive_integer)
{
    char buf[20];
    ftoa(buf, 5.0f);
    ASSERT_STR_EQ(buf, "5.0");
}

TEST(ftoa_positive_decimal)
{
    char buf[20];
    ftoa(buf, 3.1f);
    ASSERT_STR_EQ(buf, "3.1");
}

TEST(ftoa_negative)
{
    char buf[20];
    ftoa(buf, -2.5f);
    ASSERT_STR_EQ(buf, "-2.5");
}

TEST(ftoa_negative_zero)
{
    char buf[20];
    ftoa(buf, -0.3f);
    ASSERT_STR_EQ(buf, "-0.3");
}

TEST(ftoa_rounding_up)
{
    // 1.95 should round the decimal to 2.0 (frac = (0.95*10+0.5) = 10 -> carry)
    char buf[20];
    ftoa(buf, 1.95f);
    ASSERT_STR_EQ(buf, "2.0");
}

TEST(ftoa_large_number)
{
    char buf[20];
    ftoa(buf, 123.4f);
    ASSERT_STR_EQ(buf, "123.4");
}

TEST(ftoa_small_decimal)
{
    char buf[20];
    ftoa(buf, 0.1f);
    ASSERT_STR_EQ(buf, "0.1");
}

TEST(ftoa_negative_large)
{
    char buf[20];
    ftoa(buf, -45.6f);
    ASSERT_STR_EQ(buf, "-45.6");
}

void run_ftoa_tests()
{
    RUN_TEST(ftoa_zero);
    RUN_TEST(ftoa_positive_integer);
    RUN_TEST(ftoa_positive_decimal);
    RUN_TEST(ftoa_negative);
    RUN_TEST(ftoa_negative_zero);
    RUN_TEST(ftoa_rounding_up);
    RUN_TEST(ftoa_large_number);
    RUN_TEST(ftoa_small_decimal);
    RUN_TEST(ftoa_negative_large);
}
