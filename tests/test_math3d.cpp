#include "test_common.h"
#include "math3d.h"

#define EPS 0.0001f

TEST(vec4_default_constructor)
{
    Vec4 v;
    ASSERT_FLOAT_EQ(v.x, 0.0f, EPS);
    ASSERT_FLOAT_EQ(v.y, 0.0f, EPS);
    ASSERT_FLOAT_EQ(v.z, 0.0f, EPS);
    ASSERT_FLOAT_EQ(v.w, 1.0f, EPS);
}

TEST(vec4_xyz_constructor)
{
    Vec4 v(1.0f, 2.0f, 3.0f);
    ASSERT_FLOAT_EQ(v.x, 1.0f, EPS);
    ASSERT_FLOAT_EQ(v.y, 2.0f, EPS);
    ASSERT_FLOAT_EQ(v.z, 3.0f, EPS);
    ASSERT_FLOAT_EQ(v.w, 1.0f, EPS);
}

TEST(vec4_xyzw_constructor)
{
    Vec4 v(1.0f, 2.0f, 3.0f, 4.0f);
    ASSERT_FLOAT_EQ(v.w, 4.0f, EPS);
}

TEST(vec4_indexed_access)
{
    Vec4 v(10.0f, 20.0f, 30.0f, 40.0f);
    ASSERT_FLOAT_EQ(v(0), 10.0f, EPS);
    ASSERT_FLOAT_EQ(v(1), 20.0f, EPS);
    ASSERT_FLOAT_EQ(v(2), 30.0f, EPS);
    ASSERT_FLOAT_EQ(v(3), 40.0f, EPS);
}

TEST(vec4_set_values)
{
    Vec4 v;
    v.SetValues(5.0f, 6.0f, 7.0f);
    ASSERT_FLOAT_EQ(v.x, 5.0f, EPS);
    ASSERT_FLOAT_EQ(v.y, 6.0f, EPS);
    ASSERT_FLOAT_EQ(v.z, 7.0f, EPS);
    ASSERT_FLOAT_EQ(v.w, 1.0f, EPS);
}

TEST(test_mat4_identity)
{
    Mat4 m = mat4_identity();
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            ASSERT_FLOAT_EQ(m(r, c), (r == c) ? 1.0f : 0.0f, EPS);
}

TEST(test_mat4_zero)
{
    Mat4 m = mat4_zero();
    for (int i = 0; i < 16; i++)
        ASSERT_FLOAT_EQ(m.d[i], 0.0f, EPS);
}

TEST(mat4_mul_identity)
{
    Mat4 I = mat4_identity();
    Mat4 result = mat4_mul(I, I);
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            ASSERT_FLOAT_EQ(result(r, c), (r == c) ? 1.0f : 0.0f, EPS);
}

TEST(mat4_mul_vec4_identity)
{
    Mat4 I = mat4_identity();
    Vec4 v(3.0f, 5.0f, 7.0f, 1.0f);
    Vec4 r = mat4_mul_vec4(I, v);
    ASSERT_FLOAT_EQ(r.x, 3.0f, EPS);
    ASSERT_FLOAT_EQ(r.y, 5.0f, EPS);
    ASSERT_FLOAT_EQ(r.z, 7.0f, EPS);
    ASSERT_FLOAT_EQ(r.w, 1.0f, EPS);
}

TEST(mat4_mul_arbitrary)
{
    // Test A * I == A
    Mat4 A = mat4_zero();
    A(0,0) = 1; A(0,1) = 2; A(0,2) = 3; A(0,3) = 4;
    A(1,0) = 5; A(1,1) = 6; A(1,2) = 7; A(1,3) = 8;
    A(2,0) = 9; A(2,1) = 10; A(2,2) = 11; A(2,3) = 12;
    A(3,0) = 13; A(3,1) = 14; A(3,2) = 15; A(3,3) = 16;

    Mat4 I = mat4_identity();
    Mat4 result = mat4_mul(A, I);

    for (int i = 0; i < 16; i++)
        ASSERT_FLOAT_EQ(result.d[i], A.d[i], EPS);
}

TEST(mat4_scale_scalar)
{
    Mat4 I = mat4_identity();
    Mat4 s = mat4_scale_scalar(I, 3.0f);
    ASSERT_FLOAT_EQ(s(0,0), 3.0f, EPS);
    ASSERT_FLOAT_EQ(s(1,1), 3.0f, EPS);
    ASSERT_FLOAT_EQ(s(2,2), 3.0f, EPS);
    ASSERT_FLOAT_EQ(s(3,3), 3.0f, EPS);
    ASSERT_FLOAT_EQ(s(0,1), 0.0f, EPS);
}

TEST(mat4_inverse_identity)
{
    Mat4 I = mat4_identity();
    Mat4 inv = mat4_inverse(I);
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            ASSERT_FLOAT_EQ(inv(r, c), (r == c) ? 1.0f : 0.0f, EPS);
}

TEST(mat4_inverse_roundtrip)
{
    // Build a rotation matrix (45 deg around Z)
    float a = 3.14159265f / 4.0f;
    Mat4 R = mat4_zero();
    R(0,0) = cos(a);  R(0,1) = -sin(a);
    R(1,0) = sin(a);  R(1,1) = cos(a);
    R(2,2) = 1.0f;
    R(3,3) = 1.0f;

    Mat4 inv = mat4_inverse(R);
    Mat4 product = mat4_mul(R, inv);

    // R * R^-1 should be identity
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            ASSERT_FLOAT_EQ(product(r, c), (r == c) ? 1.0f : 0.0f, EPS);
}

TEST(mat4_inverse_singular)
{
    // Singular matrix (all zeros) — should return identity as fallback
    Mat4 Z = mat4_zero();
    Mat4 inv = mat4_inverse(Z);
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            ASSERT_FLOAT_EQ(inv(r, c), (r == c) ? 1.0f : 0.0f, EPS);
}

TEST(mat4_operator_mul)
{
    // Test operator* overloads
    Mat4 I = mat4_identity();
    Vec4 v(1.0f, 2.0f, 3.0f);
    Vec4 r = I * v;
    ASSERT_FLOAT_EQ(r.x, 1.0f, EPS);
    ASSERT_FLOAT_EQ(r.y, 2.0f, EPS);
    ASSERT_FLOAT_EQ(r.z, 3.0f, EPS);
}

// --- screen_to_world_xy tests ---

TEST(screen_to_world_identity)
{
    // Identity inverse = no rotation. Screen-right should map to world +X
    Mat4 inv = mat4_identity();
    float rx, ry, ux, uy;
    screen_to_world_xy(inv, rx, ry, ux, uy);
    // right direction should be along world X
    ASSERT(fabsf(rx) > 0.5f);  // significant X component
    // up direction should be along world Y
    ASSERT(fabsf(uy) > 0.5f);  // significant Y component
}

TEST(screen_to_world_normalized)
{
    // Output vectors should always be unit length
    Mat4 m = mat4_identity();
    // Apply some arbitrary scale to the matrix
    m(0,0) = 5.0f;
    m(1,1) = 3.0f;
    float rx, ry, ux, uy;
    screen_to_world_xy(m, rx, ry, ux, uy);
    float rLen = sqrtf(rx*rx + ry*ry);
    float uLen = sqrtf(ux*ux + uy*uy);
    ASSERT_FLOAT_EQ(rLen, 1.0f, 0.01f);
    ASSERT_FLOAT_EQ(uLen, 1.0f, 0.01f);
}

TEST(screen_to_world_rotated)
{
    // Build a 90-degree Z rotation inverse matrix
    // After 90-deg Z rotation, world X maps to screen Y, world Y maps to screen -X
    Mat4 inv = mat4_identity();
    float angle = PI / 2.0f;
    inv(0,0) = cosf(angle);  inv(0,1) = sinf(angle);
    inv(1,0) = -sinf(angle); inv(1,1) = cosf(angle);
    float rx, ry, ux, uy;
    screen_to_world_xy(inv, rx, ry, ux, uy);
    float rLen = sqrtf(rx*rx + ry*ry);
    float uLen = sqrtf(ux*ux + uy*uy);
    ASSERT_FLOAT_EQ(rLen, 1.0f, 0.01f);
    ASSERT_FLOAT_EQ(uLen, 1.0f, 0.01f);
}

TEST(screen_to_world_perpendicular)
{
    // Right and up directions should be perpendicular (dot product = 0)
    Mat4 inv = mat4_identity();
    float angle = PI / 4.0f; // 45 degrees
    inv(0,0) = cosf(angle);  inv(0,1) = sinf(angle);
    inv(1,0) = -sinf(angle); inv(1,1) = cosf(angle);
    float rx, ry, ux, uy;
    screen_to_world_xy(inv, rx, ry, ux, uy);
    float dot = rx * ux + ry * uy;
    ASSERT_FLOAT_EQ(dot, 0.0f, 0.01f);
}

void run_math3d_tests()
{
    RUN_TEST(vec4_default_constructor);
    RUN_TEST(vec4_xyz_constructor);
    RUN_TEST(vec4_xyzw_constructor);
    RUN_TEST(vec4_indexed_access);
    RUN_TEST(vec4_set_values);
    RUN_TEST(test_mat4_identity);
    RUN_TEST(test_mat4_zero);
    RUN_TEST(mat4_mul_identity);
    RUN_TEST(mat4_mul_vec4_identity);
    RUN_TEST(mat4_mul_arbitrary);
    RUN_TEST(mat4_scale_scalar);
    RUN_TEST(mat4_inverse_identity);
    RUN_TEST(mat4_inverse_roundtrip);
    RUN_TEST(mat4_inverse_singular);
    RUN_TEST(mat4_operator_mul);
    RUN_TEST(screen_to_world_identity);
    RUN_TEST(screen_to_world_normalized);
    RUN_TEST(screen_to_world_rotated);
    RUN_TEST(screen_to_world_perpendicular);
}
