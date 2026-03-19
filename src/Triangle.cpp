#include "Triangle.h"

int Triangle::Interpolate(const int& y, const float& slope, const Point& point)
{
	float constant = point.x - slope * point.y;
	return slope * y + constant;
}


bool Triangle::SetTriangle(const Point& A, const Point& B, const Point& C)
{
	P1 = A;
	P2 = B;
	P3 = C;
	return true;
}


void Triangle::DrawEdges(const Renderer* gRenderer, bool P1toP2, bool P2toP3, bool P3toP1, bool inBlack) const
{
	if (P1toP2)
	{
		gRenderer->DrawLine(P1.x, P1.y, P2.x, P2.y, inBlack);
	}
	if (P2toP3)
	{
		gRenderer->DrawLine(P2.x, P2.y, P3.x, P3.y, inBlack);
	}
	if (P3toP1)
	{
		gRenderer->DrawLine(P3.x, P3.y, P1.x, P1.y, inBlack);
	}
}


void Triangle::DrawSurface(const Renderer* gRenderer)
{
	Point* Points[3];
	Points[0] = &P1;
	Points[1] = &P2;
	Points[2] = &P3;

	for (int i = 0; i < 2; i++)
	{
		int min = i;
		for (int j = i; j < 3; j++)
		{
			if (Points[j]->y <= Points[min]->y)
			{
				min = j;
			}
		}
		Point* temp = Points[i];
		Points[i] = Points[min];
		Points[min] = temp;
	}

	float ex = 0.0;
	float sx = 0.0;
	bool horizontalEX = false;
	if (Points[0]->y != Points[1]->y)
	{
		ex = ((float(Points[1]->x) - float(Points[0]->x)) / (float(Points[1]->y) - float(Points[0]->y)));
	}
	else
	{
		horizontalEX = true;
	}

	if (Points[0]->y != Points[2]->y)
	{
		sx = ((float(Points[2]->x) - float(Points[0]->x)) / (float(Points[2]->y) - float(Points[0]->y)));
	}

	if (!horizontalEX)
	{
		for (int y = Points[0]->y; y < Points[1]->y; y++)
		{
			int x1 = ex * float(y - Points[0]->y) + Points[0]->x;
			int x2 = sx * float(y - Points[0]->y) + Points[0]->x;
			gRenderer->DrawLine(x1, y, x2, y);
		}
	}

	if (Points[1]->y != Points[2]->y)
	{
		ex = ((float(Points[2]->x) - float(Points[1]->x)) / (float(Points[2]->y) - float(Points[1]->y)));
	}

	for (int y = Points[1]->y; y < Points[2]->y; y++)
	{
		int x2 = ex * float(y - Points[1]->y) + Points[1]->x;
		int x1 = sx * float(y - Points[0]->y) + Points[0]->x;
		gRenderer->DrawLine(x1, y, x2, y);
	}

}


void Triangle::DrawEdgesColor(const Renderer* gRenderer, int color, bool P1toP2, bool P2toP3, bool P3toP1) const
{
	if (P1toP2)
		gRenderer->DrawLineColor(P1.x, P1.y, P2.x, P2.y, color);
	if (P2toP3)
		gRenderer->DrawLineColor(P2.x, P2.y, P3.x, P3.y, color);
	if (P3toP1)
		gRenderer->DrawLineColor(P3.x, P3.y, P1.x, P1.y, color);
}

void Triangle::DrawSurfaceColor(const Renderer* gRenderer, int color)
{
	Point* Points[3];
	Points[0] = &P1;
	Points[1] = &P2;
	Points[2] = &P3;

	for (int i = 0; i < 2; i++)
	{
		int min = i;
		for (int j = i; j < 3; j++)
		{
			if (Points[j]->y <= Points[min]->y)
				min = j;
		}
		Point* temp = Points[i];
		Points[i] = Points[min];
		Points[min] = temp;
	}

	float ex = 0.0;
	float sx = 0.0;
	bool horizontalEX = false;
	if (Points[0]->y != Points[1]->y)
		ex = ((float(Points[1]->x) - float(Points[0]->x)) / (float(Points[1]->y) - float(Points[0]->y)));
	else
		horizontalEX = true;

	if (Points[0]->y != Points[2]->y)
		sx = ((float(Points[2]->x) - float(Points[0]->x)) / (float(Points[2]->y) - float(Points[0]->y)));

	if (!horizontalEX)
	{
		for (int y = Points[0]->y; y < Points[1]->y; y++)
		{
			int x1 = ex * float(y - Points[0]->y) + Points[0]->x;
			int x2 = sx * float(y - Points[0]->y) + Points[0]->x;
			gRenderer->DrawLineColor(x1, y, x2, y, color);
		}
	}

	if (Points[1]->y != Points[2]->y)
		ex = ((float(Points[2]->x) - float(Points[1]->x)) / (float(Points[2]->y) - float(Points[1]->y)));

	for (int y = Points[1]->y; y < Points[2]->y; y++)
	{
		int x2 = ex * float(y - Points[1]->y) + Points[1]->x;
		int x1 = sx * float(y - Points[0]->y) + Points[0]->x;
		gRenderer->DrawLineColor(x1, y, x2, y, color);
	}
}

Point Triangle::GetCenterPoint()
{
	Point Centre;
	Centre.x = float(P1.x + P2.x + P3.x)/3.0;
	Centre.y= float(P1.y + P2.y + P3.y) / 3.0;
	Centre.z = float(P1.z + P2.z + P3.z) / 3.0;

	return Centre;
}

Vec4 Triangle::GetNormal()
{
	int xDir = P2.x - P1.x;
	int yDir = P2.y - P1.y;
	float zDir = P2.z - P1.z;
	Vec4 sx(xDir, yDir, zDir);

	xDir = P2.x - P3.x;
	yDir = P2.y - P3.y;
	zDir = P2.z - P3.z;
	Vec4 ex(xDir, yDir, zDir);

	xDir = sx.y * ex.z - sx.z * ex.y;
	yDir = sx.z * ex.x - sx.x * ex.z;
	zDir = sx.x * ex.y - sx.y * ex.x;

	Vec4 cross(xDir, yDir, zDir);

	return cross;
}
