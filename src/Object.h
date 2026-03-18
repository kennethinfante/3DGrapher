#ifndef OBJECT_H
#define OBJECT_H

#include "math3d.h"

class Object
{
	Mat4 TransMat;
	Mat4 InverseMat;
protected:
	bool needUpdate;
public:

	Object();

	bool ScaleGlobal(const float& x, const float& y, const float& z);

	virtual bool RotateGlobal(const float& angdX, const float& angdY, const float& angdZ);

	bool TranslationGlobal(const float& x, const float& y, const float& z);

	bool TranslationLocal(const float& x, const float& y, const float& z);

	bool ResetMatrix();

	Mat4& GetMat();

	Mat4& GetInverse();
};

#endif //OBJECT_H
