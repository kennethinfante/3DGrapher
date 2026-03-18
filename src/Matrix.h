#ifndef MATRIX_H
#define MATRIX_H

#ifndef NULL
   #define NULL 0
#endif

extern "C"
{
	#include <stdio.h>
	#include <string.h>
	#include <stdlib.h>
	#include <math.h>
}

#include "uString.h"

class Matrix
{
	friend class Vector;

	int c;
	int r;

	float& val(const int& y, const int& x);
	float valC(const int& y, const int& x) const;
	void ClearArray();
	bool SetSpace(const int& mRows, const int& mCols);
	static float Determ(float ** a, const int& n);
	Matrix GenSubMatrix(const int& ay, const int& ax) const;

public:

	float **m;

	static Matrix Identity(const int& n);

	Matrix(int mRows = 1, int mCols = 1, float initValue = 0.0);

	Matrix (const Matrix & matA);

	Matrix& Set(int mRows = 1, int mCols = 1, float initValue = 0.0);

	void operator=(const Matrix& matA);

	float& operator()(const int& y, const int& x = 0);

	Matrix operator+(const Matrix& matA) const;

	Matrix operator-(const Matrix& matA) const;

	Matrix operator-() const;

	Matrix operator*(const Matrix& matA) const;

	Matrix operator*(const float& valA) const;

	friend Matrix operator*(const float& valA, const Matrix& matA);

	Matrix operator/(const float& valA) const;

	Matrix& operator*=(const Matrix& matA);

	Matrix operator^(const int& valA) const;

	Matrix Trans() const;

	float Det() const;

	Matrix Adj() const;

	Matrix Inverse();

	bool operator==(const Matrix& matA) const;

	~Matrix();

	int Rows() const;
	int Cols() const;

};

#endif //MATRIX_H
