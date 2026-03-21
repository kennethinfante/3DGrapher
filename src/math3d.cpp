#include "math3d.h"

Mat4 mat4_identity()
{
	Mat4 m;
	for (int i = 0; i < 16; i++) m.d[i] = 0.0f;
	m.d[0] = 1.0f;
	m.d[5] = 1.0f;
	m.d[10] = 1.0f;
	m.d[15] = 1.0f;
	return m;
}

Mat4 mat4_zero()
{
	Mat4 m;
	for (int i = 0; i < 16; i++) m.d[i] = 0.0f;
	return m;
}

Mat4 mat4_mul(const Mat4& a, const Mat4& b)
{
	Mat4 r;
	for (int row = 0; row < 4; row++)
	{
		for (int col = 0; col < 4; col++)
		{
			float sum = 0.0f;
			for (int k = 0; k < 4; k++)
			{
				sum += a.d[row * 4 + k] * b.d[k * 4 + col];
			}
			r.d[row * 4 + col] = sum;
		}
	}
	return r;
}

Vec4 mat4_mul_vec4(const Mat4& m, const Vec4& v)
{
	Vec4 r;
	r.x = m.d[0] * v.x + m.d[1] * v.y + m.d[2] * v.z + m.d[3] * v.w;
	r.y = m.d[4] * v.x + m.d[5] * v.y + m.d[6] * v.z + m.d[7] * v.w;
	r.z = m.d[8] * v.x + m.d[9] * v.y + m.d[10] * v.z + m.d[11] * v.w;
	r.w = m.d[12] * v.x + m.d[13] * v.y + m.d[14] * v.z + m.d[15] * v.w;
	return r;
}

Mat4 mat4_scale_scalar(const Mat4& m, float s)
{
	Mat4 r;
	for (int i = 0; i < 16; i++)
		r.d[i] = m.d[i] * s;
	return r;
}

Mat4 mat4_inverse(const Mat4& m)
{
	// Direct cofactor expansion for 4x4 matrix - no heap allocation
	float A2323 = m(2,2) * m(3,3) - m(2,3) * m(3,2);
	float A1323 = m(2,1) * m(3,3) - m(2,3) * m(3,1);
	float A1223 = m(2,1) * m(3,2) - m(2,2) * m(3,1);
	float A0323 = m(2,0) * m(3,3) - m(2,3) * m(3,0);
	float A0223 = m(2,0) * m(3,2) - m(2,2) * m(3,0);
	float A0123 = m(2,0) * m(3,1) - m(2,1) * m(3,0);
	float A2313 = m(1,2) * m(3,3) - m(1,3) * m(3,2);
	float A1313 = m(1,1) * m(3,3) - m(1,3) * m(3,1);
	float A1213 = m(1,1) * m(3,2) - m(1,2) * m(3,1);
	float A2312 = m(1,2) * m(2,3) - m(1,3) * m(2,2);
	float A1312 = m(1,1) * m(2,3) - m(1,3) * m(2,1);
	float A1212 = m(1,1) * m(2,2) - m(1,2) * m(2,1);
	float A0313 = m(1,0) * m(3,3) - m(1,3) * m(3,0);
	float A0213 = m(1,0) * m(3,2) - m(1,2) * m(3,0);
	float A0312 = m(1,0) * m(2,3) - m(1,3) * m(2,0);
	float A0212 = m(1,0) * m(2,2) - m(1,2) * m(2,0);
	float A0113 = m(1,0) * m(3,1) - m(1,1) * m(3,0);
	float A0112 = m(1,0) * m(2,1) - m(1,1) * m(2,0);

	float det = m(0,0) * (m(1,1) * A2323 - m(1,2) * A1323 + m(1,3) * A1223)
	          - m(0,1) * (m(1,0) * A2323 - m(1,2) * A0323 + m(1,3) * A0223)
	          + m(0,2) * (m(1,0) * A1323 - m(1,1) * A0323 + m(1,3) * A0123)
	          - m(0,3) * (m(1,0) * A1223 - m(1,1) * A0223 + m(1,2) * A0123);

	if (det == 0.0f)
		return mat4_identity();

	float inv_det = 1.0f / det;

	Mat4 r;
	r(0,0) = inv_det *  (m(1,1) * A2323 - m(1,2) * A1323 + m(1,3) * A1223);
	r(0,1) = inv_det * -(m(0,1) * A2323 - m(0,2) * A1323 + m(0,3) * A1223);
	r(0,2) = inv_det *  (m(0,1) * A2313 - m(0,2) * A1313 + m(0,3) * A1213);
	r(0,3) = inv_det * -(m(0,1) * A2312 - m(0,2) * A1312 + m(0,3) * A1212);
	r(1,0) = inv_det * -(m(1,0) * A2323 - m(1,2) * A0323 + m(1,3) * A0223);
	r(1,1) = inv_det *  (m(0,0) * A2323 - m(0,2) * A0323 + m(0,3) * A0223);
	r(1,2) = inv_det * -(m(0,0) * A2313 - m(0,2) * A0313 + m(0,3) * A0213);
	r(1,3) = inv_det *  (m(0,0) * A2312 - m(0,2) * A0312 + m(0,3) * A0212);
	r(2,0) = inv_det *  (m(1,0) * A1323 - m(1,1) * A0323 + m(1,3) * A0123);
	r(2,1) = inv_det * -(m(0,0) * A1323 - m(0,1) * A0323 + m(0,3) * A0123);
	r(2,2) = inv_det *  (m(0,0) * A1313 - m(0,1) * A0313 + m(0,3) * A0113);
	r(2,3) = inv_det * -(m(0,0) * A1312 - m(0,1) * A0312 + m(0,3) * A0112);
	r(3,0) = inv_det * -(m(1,0) * A1223 - m(1,1) * A0223 + m(1,2) * A0123);
	r(3,1) = inv_det *  (m(0,0) * A1223 - m(0,1) * A0223 + m(0,2) * A0123);
	r(3,2) = inv_det * -(m(0,0) * A1213 - m(0,1) * A0213 + m(0,2) * A0113);
	r(3,3) = inv_det *  (m(0,0) * A1212 - m(0,1) * A0212 + m(0,2) * A0112);

	return r;
}

float yaw_flip(const Mat4& inv)
{
	// inv(1,2) is the Z axis's projection onto screen Y.
	// Negative = Z points up on screen (normal viewing from above).
	// Positive = Z points down (viewing from below — clock from behind).
	return inv(1,2) >= 0 ? -1.0f : 1.0f;
}

float extract_yaw(const Mat4& m)
{
	// The first column of TransMat encodes the effective yaw:
	// m(0,0) ~ cos(yaw), m(1,0) ~ sin(yaw)
	return atan2(m(1,0), m(0,0));
}

void screen_to_world_xy(const Mat4& inv, float &rightX, float &rightY, float &upX, float &upY)
{
	// Screen projection of world X-axis unit vector
	float ax = inv(0, 0);
	float ay = inv(1, 0);

	// Screen projection of world Y-axis unit vector (negated Y for screen coords)
	float bx = -inv(0, 1);
	float by = -inv(1, 1);

	// Invert the 2x2 matrix [ax bx; ay by] to get world from screen
	float det = ax * by - bx * ay;
	if (det == 0.0f) det = 0.001f;

	// Screen-right (1, 0) in world XY:
	rightX =  by / det;
	rightY = -bx / det;

	// Screen-up (0, -1) in world XY (screen Y is flipped):
	upX = -(-ay / det);
	upY = -(ax / det);

	// Normalize so movement is consistent regardless of zoom/scale
	float rLen = sqrtf(rightX * rightX + rightY * rightY);
	if (rLen > 0.0001f) { rightX /= rLen; rightY /= rLen; }

	float uLen = sqrtf(upX * upX + upY * upY);
	if (uLen > 0.0001f) { upX /= uLen; upY /= uLen; }
}
