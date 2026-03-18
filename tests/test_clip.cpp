#include "test_common.h"
#include "clip.h"

// Test screen: 128x64 (same as calculator)
#define W 128
#define H 64

TEST(clip_fully_inside)
{
    int x1=10, y1=10, x2=50, y2=30;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x1 == 10); ASSERT(y1 == 10);
    ASSERT(x2 == 50); ASSERT(y2 == 30);
}

TEST(clip_fully_outside_left)
{
    int x1=-10, y1=10, x2=-5, y2=30;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == false);
}

TEST(clip_fully_outside_right)
{
    int x1=200, y1=10, x2=300, y2=30;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == false);
}

TEST(clip_fully_outside_above)
{
    int x1=10, y1=-20, x2=50, y2=-5;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == false);
}

TEST(clip_fully_outside_below)
{
    int x1=10, y1=100, x2=50, y2=200;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == false);
}

TEST(clip_crosses_right_edge)
{
    int x1=100, y1=32, x2=200, y2=32;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x1 == 100); ASSERT(y1 == 32);
    ASSERT(x2 == 127); ASSERT(y2 == 32);
}

TEST(clip_crosses_left_edge)
{
    int x1=-50, y1=32, x2=50, y2=32;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x1 == 0);   ASSERT(y1 == 32);
    ASSERT(x2 == 50);  ASSERT(y2 == 32);
}

TEST(clip_crosses_top_edge)
{
    int x1=64, y1=-30, x2=64, y2=30;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x1 == 64); ASSERT(y1 == 0);
    ASSERT(x2 == 64); ASSERT(y2 == 30);
}

TEST(clip_crosses_bottom_edge)
{
    int x1=64, y1=30, x2=64, y2=100;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x1 == 64); ASSERT(y1 == 30);
    ASSERT(x2 == 64); ASSERT(y2 == 63);
}

TEST(clip_diagonal_both_outside)
{
    // Line from (-10, -10) to (200, 100) — crosses the screen diagonally
    int x1=-10, y1=-10, x2=200, y2=100;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    // Both endpoints should now be within screen bounds
    ASSERT(x1 >= 0 && x1 <= 127);
    ASSERT(y1 >= 0 && y1 <= 63);
    ASSERT(x2 >= 0 && x2 <= 127);
    ASSERT(y2 >= 0 && y2 <= 63);
}

TEST(clip_extreme_coordinates)
{
    // Simulates the artifact case: a vertex projects far off-screen
    int x1=64, y1=32, x2=5000, y2=32;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x2 == 127);
}

TEST(clip_negative_extreme)
{
    int x1=64, y1=32, x2=-5000, y2=32;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
    ASSERT(x2 == 0);
}

TEST(clip_both_endpoints_same_point_inside)
{
    int x1=64, y1=32, x2=64, y2=32;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == true);
}

TEST(clip_both_endpoints_same_point_outside)
{
    int x1=-5, y1=-5, x2=-5, y2=-5;
    ASSERT(clip_line(x1, y1, x2, y2, W, H) == false);
}

void run_clip_tests()
{
    RUN_TEST(clip_fully_inside);
    RUN_TEST(clip_fully_outside_left);
    RUN_TEST(clip_fully_outside_right);
    RUN_TEST(clip_fully_outside_above);
    RUN_TEST(clip_fully_outside_below);
    RUN_TEST(clip_crosses_right_edge);
    RUN_TEST(clip_crosses_left_edge);
    RUN_TEST(clip_crosses_top_edge);
    RUN_TEST(clip_crosses_bottom_edge);
    RUN_TEST(clip_diagonal_both_outside);
    RUN_TEST(clip_extreme_coordinates);
    RUN_TEST(clip_negative_extreme);
    RUN_TEST(clip_both_endpoints_same_point_inside);
    RUN_TEST(clip_both_endpoints_same_point_outside);
}
