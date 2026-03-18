#include "Object.h"

Object::Object()
{
	TransMat = mat4_identity();
	needUpdate = true;
}

bool Object::ScaleGlobal(const float& x, const float& y, const float& z)
{
	Mat4 scaleMat = mat4_zero();
	scaleMat(0,0) = x;
	scaleMat(1,1) = y;
	scaleMat(2,2) = z;
	scaleMat(3,3) = 1;

	TransMat = scaleMat * TransMat;
	needUpdate = true;
	return true;
}

bool Object::RotateGlobal(const float& angdX, const float& angdY, const float& angdZ)
{
	float angX = (PI / 180.0f) * angdX;
	float angY = (PI / 180.0f) * angdY;
	float angZ = (PI / 180.0f) * angdZ;

	Mat4 rotX = mat4_zero();
	rotX(0,0) = 1;
	rotX(1,1) = cos(angX);
	rotX(1,2) = -sin(angX);
	rotX(2,1) = sin(angX);
	rotX(2,2) = cos(angX);
	rotX(3,3) = 1;

	Mat4 rotY = mat4_zero();
	rotY(0,0) = cos(angY);
	rotY(0,2) = sin(angY);
	rotY(1,1) = 1;
	rotY(2,0) = -sin(angY);
	rotY(2,2) = cos(angY);
	rotY(3,3) = 1;

	Mat4 rotZ = mat4_zero();
	rotZ(0,0) = cos(angZ);
	rotZ(0,1) = -sin(angZ);
	rotZ(1,0) = sin(angZ);
	rotZ(1,1) = cos(angZ);
	rotZ(2,2) = 1;
	rotZ(3,3) = 1;

	TransMat = rotZ * rotY * rotX * TransMat;
	needUpdate = true;
	return true;
}

bool Object::TranslationGlobal(const float& x, const float& y, const float& z)
{
	Mat4 t = mat4_identity();
	t(0,3) = x;
	t(1,3) = y;
	t(2,3) = z;

	TransMat = t * TransMat;
	needUpdate = true;
	return true;
}

bool Object::TranslationLocal(const float& x, const float& y, const float& z)
{
	Vec4 v(x, y, z);
	Vec4 result = TransMat * v;

	TransMat(0, 3) = result.x;
	TransMat(1, 3) = result.y;
	TransMat(2, 3) = result.z;
	TransMat(3, 3) = result.w;

	needUpdate = true;
	return true;
}

bool Object::ResetMatrix()
{
	TransMat = mat4_identity();
	needUpdate = true;
	return true;
}

Mat4& Object::GetMat()
{
	return TransMat;
}

Mat4& Object::GetInverse()
{
	if (needUpdate == false)
	{
		return InverseMat;
	}

	InverseMat = mat4_inverse(TransMat);
	needUpdate = false;
	return InverseMat;
}
