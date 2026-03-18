#ifndef VECTOR_H
#define VECTOR_H

#include "Matrix.h"

class Vector : public Matrix
{
public:

	Vector();
	Vector(const float& x, const float& y, const float& z);

	void SetValues(const float& x, const float& y, const float& z);

	void operator=(const Matrix& matA);

	~Vector();

};

#endif //VECTOR_H
