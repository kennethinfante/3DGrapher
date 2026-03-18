#ifndef FUNCTION_H
#define FUNCTION_H

#include "uString.h"
#include "math3d.h"
#include "Mesh.h"
#include "Evaluate.h"

class Function
{
	uString equation;
	bool drawable;

	int Xgrid;
	int Ygrid;

	Vec4 lowerBoundary;
	Vec4 UpperBoundary;

	Mesh object;

public:

	Function();

	bool SetGridRes(int x, int y);
	void ClearGrid();

	bool SetEquation(uString& text);
	uString& GetEquation();

	bool UpdateGrid(Vec4& min, Vec4& max);
	int GetGrid(const int& x, const int& y);

	int CalculateSpaceRequired(int x, int y);

	Mesh& GetObject();

	void SetDrawable(bool state);

	bool IsDrawable();

	Vec4 GetLowerBoundary();
	Vec4 GetUpperBoundary();

};

#endif
