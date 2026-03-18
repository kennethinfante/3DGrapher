#ifndef POINT_H
#define POINT_H

#include "math3d.h"

class Point
{

public:

	int x;
	int y;
	float z;

	//constructor
	Point(int mX = 0, int mY = 0, float mZ = 0.0);

	//copy constructor
	Point(Vec4 vecA);

};

#endif
