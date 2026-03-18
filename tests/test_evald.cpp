#include "test_common.h"

extern "C" {
#include "EVALD.h"
}

static double eval(const char *expr, int expected_err = E_OK)
{
    double result = 0.0;
    int epos = 0;
    int err = EvaluateD((char *)expr, &result, &epos);
    ASSERT(err == expected_err);
    return result;
}

TEST(eval_constant)
{
    ASSERT_FLOAT_EQ(eval("5"), 5.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("3.14"), 3.14, 0.001);
    ASSERT_FLOAT_EQ(eval("0"), 0.0, 0.0001);
}

TEST(eval_addition)
{
    ASSERT_FLOAT_EQ(eval("2+3"), 5.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("1+2+3"), 6.0, 0.0001);
}

TEST(eval_subtraction)
{
    ASSERT_FLOAT_EQ(eval("10-3"), 7.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("5-10"), -5.0, 0.0001);
}

TEST(eval_multiplication)
{
    ASSERT_FLOAT_EQ(eval("4*5"), 20.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("3*0"), 0.0, 0.0001);
}

TEST(eval_division)
{
    ASSERT_FLOAT_EQ(eval("10/2"), 5.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("7/2"), 3.5, 0.0001);
}

TEST(eval_exponent)
{
    ASSERT_FLOAT_EQ(eval("2^10"), 1024.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("3^2"), 9.0, 0.0001);
}

TEST(eval_parentheses)
{
    ASSERT_FLOAT_EQ(eval("(2+3)*4"), 20.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("2*(3+4)"), 14.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("((1+2))"), 3.0, 0.0001);
}

TEST(eval_negative)
{
    ASSERT_FLOAT_EQ(eval("-5"), -5.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("-3+7"), 4.0, 0.0001);
}

TEST(eval_functions_trig)
{
    ASSERT_FLOAT_EQ(eval("Sin(0)"), 0.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("Cos(0)"), 1.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("Tan(0)"), 0.0, 0.0001);
}

TEST(eval_functions_sqrt)
{
    ASSERT_FLOAT_EQ(eval("Sqrt(4)"), 2.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("Sqrt(9)"), 3.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("Sqrt(0)"), 0.0, 0.0001);
}

TEST(eval_functions_exp_log)
{
    ASSERT_FLOAT_EQ(eval("Exp(0)"), 1.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("Ln(1)"), 0.0, 0.0001);   // Ln = natural log
    ASSERT_FLOAT_EQ(eval("Log(100)"), 2.0, 0.0001); // Log = log10
}

TEST(eval_functions_misc)
{
    ASSERT_FLOAT_EQ(eval("Abs(-7)"), 7.0, 0.0001);
}

TEST(eval_setxy)
{
    SetXY(3.0, 4.0);
    ASSERT_FLOAT_EQ(eval("x+y"), 7.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("X+Y"), 7.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("x^2+y^2"), 25.0, 0.0001);
}

TEST(eval_setxy_equation)
{
    // Test the equation the user was graphing
    SetXY(1.0, 1.0);
    ASSERT_FLOAT_EQ(eval("Sqrt(x^2+y^2)"), sqrt(2.0), 0.001);

    SetXY(3.0, 4.0);
    ASSERT_FLOAT_EQ(eval("Sqrt(x^2+y^2)"), 5.0, 0.001);
}

TEST(eval_complex_expression)
{
    SetXY(2.0, 3.0);
    ASSERT_FLOAT_EQ(eval("x^2+y^2"), 13.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("Sqrt(x^2+y^2)-3"), sqrt(13.0) - 3.0, 0.001);
    ASSERT_FLOAT_EQ(eval("Sin(x)*Cos(y)"), sin(2.0) * cos(3.0), 0.001);
}

TEST(eval_order_of_operations)
{
    ASSERT_FLOAT_EQ(eval("2+3*4"), 14.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("2*3+4"), 10.0, 0.0001);
    ASSERT_FLOAT_EQ(eval("2^3^2"), 64.0, 0.0001); // left-associative: (2^3)^2 = 64
}

TEST(eval_error_empty)
{
    double result = 0.0;
    int epos = 0;
    int err = EvaluateD((char *)"", &result, &epos);
    ASSERT(err == E_EMPTY);
}

TEST(eval_error_unbalanced)
{
    double result = 0.0;
    int epos = 0;
    int err = EvaluateD((char *)"(2+3", &result, &epos);
    ASSERT(err == E_UNBALAN);
}

void run_evald_tests()
{
    RUN_TEST(eval_constant);
    RUN_TEST(eval_addition);
    RUN_TEST(eval_subtraction);
    RUN_TEST(eval_multiplication);
    RUN_TEST(eval_division);
    RUN_TEST(eval_exponent);
    RUN_TEST(eval_parentheses);
    RUN_TEST(eval_negative);
    RUN_TEST(eval_functions_trig);
    RUN_TEST(eval_functions_sqrt);
    RUN_TEST(eval_functions_exp_log);
    RUN_TEST(eval_functions_misc);
    RUN_TEST(eval_setxy);
    RUN_TEST(eval_setxy_equation);
    RUN_TEST(eval_complex_expression);
    RUN_TEST(eval_order_of_operations);
    RUN_TEST(eval_error_empty);
    RUN_TEST(eval_error_unbalanced);
}
