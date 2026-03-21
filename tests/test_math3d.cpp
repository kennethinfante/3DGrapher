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

// --- rotation matrix tests ---

TEST(rotation_x_90)
{
    // 90-degree rotation around X: Y -> Z, Z -> -Y
    Mat4 rot = mat4_identity();
    float a = PI / 2.0f;
    rot(1,1) = cosf(a);  rot(1,2) = -sinf(a);
    rot(2,1) = sinf(a);  rot(2,2) = cosf(a);

    Vec4 v(0, 1, 0);  // point along Y
    Vec4 r = rot * v;
    ASSERT_FLOAT_EQ(r.x, 0.0f, EPS);
    ASSERT_FLOAT_EQ(r.y, 0.0f, EPS);
    ASSERT_FLOAT_EQ(r.z, 1.0f, EPS);  // should now be along Z
}

TEST(rotation_z_90)
{
    // 90-degree rotation around Z: X -> Y, Y -> -X
    Mat4 rot = mat4_identity();
    float a = PI / 2.0f;
    rot(0,0) = cosf(a);  rot(0,1) = -sinf(a);
    rot(1,0) = sinf(a);  rot(1,1) = cosf(a);

    Vec4 v(1, 0, 0);  // point along X
    Vec4 r = rot * v;
    ASSERT_FLOAT_EQ(r.x, 0.0f, EPS);
    ASSERT_FLOAT_EQ(r.y, 1.0f, EPS);  // should now be along Y
    ASSERT_FLOAT_EQ(r.z, 0.0f, EPS);
}

TEST(rotation_y_180)
{
    // 180-degree rotation around Y: X -> -X, Z -> -Z
    Mat4 rot = mat4_identity();
    float a = PI;
    rot(0,0) = cosf(a);  rot(0,2) = sinf(a);
    rot(2,0) = -sinf(a); rot(2,2) = cosf(a);

    Vec4 v(1, 0, 1);
    Vec4 r = rot * v;
    ASSERT_FLOAT_EQ(r.x, -1.0f, EPS);
    ASSERT_FLOAT_EQ(r.y, 0.0f, EPS);
    ASSERT_FLOAT_EQ(r.z, -1.0f, EPS);
}

TEST(rotation_preserves_length)
{
    // Any rotation should preserve vector length
    Mat4 rot = mat4_identity();
    float a = PI / 3.0f; // 60 degrees around Z
    rot(0,0) = cosf(a);  rot(0,1) = -sinf(a);
    rot(1,0) = sinf(a);  rot(1,1) = cosf(a);

    Vec4 v(3.0f, 4.0f, 0.0f);
    float lenBefore = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    Vec4 r = rot * v;
    float lenAfter = sqrtf(r.x*r.x + r.y*r.y + r.z*r.z);
    ASSERT_FLOAT_EQ(lenBefore, lenAfter, EPS);
}

TEST(rotation_combined)
{
    // Two 90-degree rotations around Z should equal one 180-degree rotation
    Mat4 rot90 = mat4_identity();
    float a = PI / 2.0f;
    rot90(0,0) = cosf(a);  rot90(0,1) = -sinf(a);
    rot90(1,0) = sinf(a);  rot90(1,1) = cosf(a);

    Mat4 rot180 = rot90 * rot90;
    Vec4 v(1, 0, 0);
    Vec4 r = rot180 * v;
    ASSERT_FLOAT_EQ(r.x, -1.0f, EPS);
    ASSERT_FLOAT_EQ(r.y, 0.0f, EPS);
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

// --- yaw_flip tests ---

TEST(yaw_flip_z_up)
{
    // Z points up on screen: inv(1,2) < 0 → flip = +1 (no flip)
    Mat4 inv = mat4_identity();
    inv(1,2) = -1.0f;  // Z projects to negative screen Y = up
    ASSERT_FLOAT_EQ(yaw_flip(inv), 1.0f, EPS);
}

TEST(yaw_flip_z_down)
{
    // Z points down on screen: inv(1,2) > 0 → flip = -1
    Mat4 inv = mat4_identity();
    inv(1,2) = 1.0f;  // Z projects to positive screen Y = down
    ASSERT_FLOAT_EQ(yaw_flip(inv), -1.0f, EPS);
}

TEST(yaw_flip_z_exact_zero)
{
    // At exactly 90° pitch, inv(1,2) = 0 → treat as flipped
    Mat4 inv = mat4_identity();
    inv(1,2) = 0.0f;
    ASSERT_FLOAT_EQ(yaw_flip(inv), -1.0f, EPS);
}

TEST(yaw_flip_z_barely_negative)
{
    // Just above the threshold — Z still points up
    Mat4 inv = mat4_identity();
    inv(1,2) = -0.001f;
    ASSERT_FLOAT_EQ(yaw_flip(inv), 1.0f, EPS);
}

// --- extract_yaw tests ---

TEST(extract_yaw_identity)
{
    // Identity matrix: yaw = 0
    Mat4 m = mat4_identity();
    ASSERT_FLOAT_EQ(extract_yaw(m), 0.0f, EPS);
}

TEST(extract_yaw_90)
{
    // RotZ(90°) matrix: m(0,0) = cos(90) ≈ 0, m(1,0) = sin(90) ≈ 1
    Mat4 m = mat4_identity();
    float a = PI / 2.0f;
    m(0,0) = cosf(a);  m(0,1) = -sinf(a);
    m(1,0) = sinf(a);  m(1,1) = cosf(a);
    ASSERT_FLOAT_EQ(extract_yaw(m), PI / 2.0f, 0.01f);
}

TEST(extract_yaw_neg135)
{
    // RotZ(-135°): the default yaw angle
    Mat4 m = mat4_identity();
    float a = -135.0f * PI / 180.0f;
    m(0,0) = cosf(a);  m(0,1) = -sinf(a);
    m(1,0) = sinf(a);  m(1,1) = cosf(a);
    ASSERT_FLOAT_EQ(extract_yaw(m), a, 0.01f);
}

TEST(extract_yaw_180)
{
    // RotZ(180°): m(0,0) = -1, m(1,0) = 0
    Mat4 m = mat4_identity();
    m(0,0) = -1.0f;  m(0,1) = 0.0f;
    m(1,0) = 0.0f;   m(1,1) = -1.0f;
    ASSERT_FLOAT_EQ(extract_yaw(m), PI, 0.01f);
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
    RUN_TEST(rotation_x_90);
    RUN_TEST(rotation_z_90);
    RUN_TEST(rotation_y_180);
    RUN_TEST(rotation_preserves_length);
    RUN_TEST(rotation_combined);
    RUN_TEST(screen_to_world_identity);
    RUN_TEST(screen_to_world_normalized);
    RUN_TEST(screen_to_world_rotated);
    RUN_TEST(screen_to_world_perpendicular);
    RUN_TEST(yaw_flip_z_up);
    RUN_TEST(yaw_flip_z_down);
    RUN_TEST(yaw_flip_z_exact_zero);
    RUN_TEST(yaw_flip_z_barely_negative);
    RUN_TEST(extract_yaw_identity);
    RUN_TEST(extract_yaw_90);
    RUN_TEST(extract_yaw_neg135);
    RUN_TEST(extract_yaw_180);
}
