#include "Point.h"

Point::Point(int mX, int mY, float mZ)
{
	this->x = mX;
	this->y = mY;
	this->z = mZ;
}

Point::Point(Vec4 vecA)
{
	this->x = int(vecA.x);
	this->y = int(vecA.y);
	this->z = vecA.z;
}
