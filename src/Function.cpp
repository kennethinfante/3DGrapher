#include "Function.h"

Function::Function()
{
	this->Xgrid = 0;
	this->Ygrid = 0;

	this->SetDrawable(false);
}

bool Function::SetGridRes(int x, int y)
{
	if (!drawable)
	{
		uString::ErrorPrint("Equation isn't drawable, won't set the grid res");
		return false;
	}
	this->Xgrid = x;
	this->Ygrid = y;

	int verticesNo = x * y;
	int squareNo = (x - 1) * (y - 1);
	int triNo = 2 * squareNo;
	int indicesNo = triNo * 3;
	return object.SetSpace(verticesNo, indicesNo);
}

int Function::CalculateSpaceRequired(int x, int y)
{
	int verticesNo = x * y;
	int squareNo = (x - 1) * (y - 1);
	int triNo = 2 * squareNo;
	int indicesNo = triNo * 3;

	// Two Vec4 per vertex (position + pixel) plus indices
	int spaceRequired = (sizeof(Vec4) * 2) * verticesNo + sizeof(int) * indicesNo;

	return spaceRequired;
}


void Function::ClearGrid()
{
	object.ClearSpace();
}

bool Function::SetEquation(uString& text)
{
	equation = text;
	return true;
}

uString& Function::GetEquation()
{
	return this->equation;
}

bool Function::UpdateGrid(Vec4& min, Vec4& max)
{
	if (!drawable)
	{
		uString::ErrorPrint("Equation isn't drawable, therefore can't update function grid");
		return false;
	}

	if(Xgrid <= 1 || Ygrid <= 1)
	{
		uString::ErrorPrint("Invalid grid resolution. Maybe it hasn't been set");
		return false;
	}

	float Ystep = (float) (max(1) - min(1)) / ((float)this->Ygrid - 1.0);
	float Xstep = (float) (max(0) - min(0)) / ((float)this->Xgrid - 1.0);

	float Xvalue = min(0);
	int counter = 0;
	for(int x = 0; x < Xgrid; x++)
	{
		float Yvalue = min(1);
		for (int y = 0; y < Ygrid; y++)
		{
			int eCode = 0;
			float result = 0.0;
			result = Evaluate::Eval(this->GetEquation(), Xvalue, Yvalue, &eCode);

			if (eCode != 0 && x == 0 && y == 0)
			{
				// Show parse error on first evaluation only
				const char *msgs[] = {"OK","Syntax error","Bad parenthesis",
					"Divide by zero","Unknown variable","Max vars exceeded",
					"Unknown function","Wrong # of args","Missing argument","Empty expression"};
				if (eCode >= 0 && eCode <= 9)
					uString::ErrorPrint(msgs[eCode]);
				else
					uString::ErrorPrint("Eval error");
			}

			float Zvalue = result;

			object.GetVertex(GetGrid(x, y)).x = Xvalue;
			object.GetVertex(GetGrid(x, y)).y = Yvalue;
			object.GetVertex(GetGrid(x, y)).z = Zvalue;

			Yvalue += Ystep;

			if(Yvalue > (max(1) + Ystep) + 0.5)
			{
				uString::ErrorPrint("y variable exceeding Ymax");
				return false;
			}

			counter++;

			if(counter > 72000)
			{
				uString::ErrorPrint("looping too many times");
				return false;
			}
		}
		Xvalue += Xstep;

		if(Xvalue > (max(0) + Xstep) + 0.5)
		{
			uString::ErrorPrint("x variable exceeding Xmax");
			return false;
		}
	}

	int index = 0;
	int NumTriRow = Xgrid - 1;
	int NumTriCol = Ygrid - 1;
	for (int rowTri = 0; rowTri < NumTriRow; rowTri++)
	{
		for (int colTri = 0; colTri < NumTriCol; colTri++)
		{
			object.GetIndice(index) = GetGrid(rowTri + 1, colTri);
			index++;

			object.GetIndice(index) = GetGrid(rowTri, colTri);
			index++;

			object.GetIndice(index) = GetGrid(rowTri, colTri + 1);
			index++;

			object.GetIndice(index) = GetGrid(rowTri, colTri + 1);
			index++;

			object.GetIndice(index) = GetGrid(rowTri + 1, colTri + 1);
			index++;

			object.GetIndice(index) = GetGrid(rowTri + 1, colTri);
			index++;
		}
	}

	lowerBoundary = min;
	UpperBoundary = max;
	return true;
}


int Function::GetGrid(const int& x, const int& y)
{
	if (x < 0 || x >= Xgrid)
	{
		uString::ErrorPrint("Trying to acess a grid location outofboundies on the x axis");
	}
	else if (y < 0 || y >= Ygrid)
	{
		uString::ErrorPrint("Trying to acess a grid location outofboundies on the y axis");
	}

	return x * Ygrid + y;
}



Mesh& Function::GetObject()
{
	return object;
}

void Function::SetDrawable(bool state)
{
	if(state == true)
	{
		if(equation.GetLen() != 0)
		{
			this->drawable = true;
		}
		else
		{
			this->drawable = false;
		}
	}
	else
	{
		this->drawable = false;
	}
}


bool Function::IsDrawable()
{
	return this->drawable;
}


Vec4 Function::GetLowerBoundary()
{
	return this->lowerBoundary;
}


Vec4 Function::GetUpperBoundary()
{
	return this->UpperBoundary;
}
