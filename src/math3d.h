#ifndef MATH3D_H
#define MATH3D_H

extern "C" {
	#include <math.h>
}

#define PI 3.14159265f

// 4-component vector with inline storage (no heap allocation)
struct Vec4 {
	float x, y, z, w;

	Vec4() : x(0), y(0), z(0), w(1) {}
	Vec4(float ax, float ay, float az) : x(ax), y(ay), z(az), w(1) {}
	Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

	void SetValues(float ax, float ay, float az) {
		x = ax; y = ay; z = az; w = 1.0f;
	}

	// Indexed access for compatibility with old code using vec(0), vec(1), etc.
	float& operator()(int i) {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			default: return w;
		}
	}

	float operator()(int i) const {
		switch(i) {
			case 0: return x;
			case 1: return y;
			case 2: return z;
			default: return w;
		}
	}
};

// 4x4 matrix with inline storage (no heap allocation)
// Row-major: d[row*4+col]
struct Mat4 {
	float d[16];

	float& operator()(int row, int col) { return d[row * 4 + col]; }
	float operator()(int row, int col) const { return d[row * 4 + col]; }
};

// Mat4 construction
Mat4 mat4_identity();
Mat4 mat4_zero();

// Mat4 operations
Mat4 mat4_mul(const Mat4& a, const Mat4& b);
Vec4 mat4_mul_vec4(const Mat4& m, const Vec4& v);
Mat4 mat4_scale_scalar(const Mat4& m, float s);
Mat4 mat4_inverse(const Mat4& m);

// Operator overloads for natural syntax
inline Mat4 operator*(const Mat4& a, const Mat4& b) { return mat4_mul(a, b); }
inline Vec4 operator*(const Mat4& m, const Vec4& v) { return mat4_mul_vec4(m, v); }

// Returns -1 if viewing from below the XY plane (Z points down on screen),
// +1 if viewing from above (Z points up). Used to flip yaw direction
// so LEFT/RIGHT stay visually consistent — like watching a clock from behind.
float yaw_flip(const Mat4& inv);

// Extract the effective yaw angle (radians) from a transformation matrix.
// Uses atan2 on the first column — always reflects the true orientation,
// unlike rotHist which drifts from accumulated increments.
float extract_yaw(const Mat4& m);

// Screen-to-world direction mapping for trace mode
// Given an inverse view matrix, compute normalized world XY directions
// for screen-right and screen-up movements
void screen_to_world_xy(const Mat4& inv, float &rightX, float &rightY, float &upX, float &upY);

#endif // MATH3D_H
