#include "View.h"


View::View(Renderer* origRenderer, VWindow * origViewWindow) : Object(), OrthMat(mat4_zero()), viewProjMat(mat4_zero()), viewProjDirty(true), rotHist()
{
	this->Reset();
	gRenderer = origRenderer;
	viewWindow = origViewWindow;
}

bool View::RotateGlobal(const float& angdX, const float& angdY, const float& angdZ)
{
	rotHist(0) += angdX;
	rotHist(1) += angdY;
	rotHist(2) += angdZ;

	Object::RotateGlobal(angdX, angdY, angdZ);
	viewProjDirty = true;

	return true;
}

bool View::ViewBoundaries(const float& width, const float& height, const float& near, const float& far)
{
	this->width = width;
	this->height = height;
	this->near = near;
	this->far = far;

	OrthMat = mat4_zero();
	OrthMat(0,0) = 2.0f/width;
	OrthMat(1,1) = 2.0f/height;
	OrthMat(2,2) = 1.0f/(far - near);
	OrthMat(2,3) = -near / (far - near);
	OrthMat(3,3) = 1.0f;
	viewProjDirty = true;
	return true;
}


const Mat4& View::GetViewProj()
{
	// Recompute if either the OrthMat or the transform changed
	if (viewProjDirty || needUpdate)
	{
		viewProjMat = OrthMat * this->GetInverse();
		viewProjDirty = false;
	}
	return viewProjMat;
}

Vec4 View::TransformationCoor(const Vec4& vec1)
{
	return this->GetInverse() * vec1;
}

Vec4 View::OrthProject(const Vec4& vec1)
{
	return OrthMat * vec1;
}

Vec4 View::Project3Dto2D(const Vec4& vec1)
{
	Vec4 temp = vec1;
	temp.x *= viewWindow->GetSettings().xScaling;
	temp.y *= -viewWindow->GetSettings().yScaling;
	temp.z *= viewWindow->GetSettings().zScaling;

	// Single matrix-vector multiply instead of two
	Vec4 screen = GetViewProj() * temp;

	float middleWidth = float(gRenderer->SCREEN_WIDTH) / 2.0f;
	screen.x = screen.x * middleWidth + middleWidth;

	float middleHeight = float(gRenderer->SCREEN_HEIGHT) / 2.0f;
	screen.y = screen.y * middleHeight + middleHeight;

	screen.z = screen.z * middleHeight * 0.1f;

	return screen;
}

void View::DrawLine3D(float x1, float y1, float z1, float x2, float y2, float z2, bool inBlack)
{
	x1 *= viewWindow->GetSettings().xScaling;
	x2 *= viewWindow->GetSettings().xScaling;

	y1 *= -viewWindow->GetSettings().yScaling;
	y2 *= -viewWindow->GetSettings().yScaling;

	z1 *= viewWindow->GetSettings().zScaling;
	z2 *= viewWindow->GetSettings().zScaling;

	Mat4 inv = this->GetInverse();
	float mX1 = inv(0, 0) * x1 + inv(0, 1) * y1 + inv(0, 2) * z1 + 1 * inv(0, 3);
	float mY1 = inv(1, 0) * x1 + inv(1, 1) * y1 + inv(1, 2) * z1 + 1 * inv(1, 3);
	float mZ1 = inv(2, 0) * x1 + inv(2, 1) * y1 + inv(2, 2) * z1 + 1 * inv(2, 3);

	float mX2 = inv(0, 0) * x2 + inv(0, 1) * y2 + inv(0, 2) * z2 + 1 * inv(0, 3);
	float mY2 = inv(1, 0) * x2 + inv(1, 1) * y2 + inv(1, 2) * z2 + 1 * inv(1, 3);
	float mZ2 = inv(2, 0) * x2 + inv(2, 1) * y2 + inv(2, 2) * z2 + 1 * inv(2, 3);


	x1 = OrthMat(0, 0) * mX1 + OrthMat(0, 1) * mY1 + OrthMat(0, 2) * mZ1;
	y1 = OrthMat(1, 0) * mX1 + OrthMat(1, 1) * mY1 + OrthMat(1, 2) * mZ1;
	z1 = OrthMat(2, 0) * mX1 + OrthMat(2, 1) * mY1 + OrthMat(2, 2) * mZ1;

	x2 = OrthMat(0, 0) * mX2 + OrthMat(0, 1) * mY2 + OrthMat(0, 2) * mZ2;
	y2 = OrthMat(1, 0) * mX2 + OrthMat(1, 1) * mY2 + OrthMat(1, 2) * mZ2;
	z2 = OrthMat(2, 0) * mX2 + OrthMat(2, 1) * mY2 + OrthMat(2, 2) * mZ2;

	float middleWidth = float(gRenderer->SCREEN_WIDTH) / 2.0f;
	float middleHeight = float(gRenderer->SCREEN_HEIGHT) / 2.0f;
	x1 = x1 * middleWidth + middleWidth;
	y1 = y1 * middleHeight + middleHeight;
	z1 = z1 * middleHeight * 0.1f;

	x2 = x2 * middleWidth + middleWidth;
	y2 = y2 * middleHeight + middleHeight;
	z2 = z2 * middleHeight * 0.1f;

	gRenderer->DrawLine(x1, y1, x2, y2, inBlack);
}

bool View::Reset(int widthRange, int heightRange)
{
	rotHist.SetValues(0,0,1);
	this->ResetMatrix();
	viewProjDirty = true;

	this->RotateGlobal(-90.0, 0.0, 0.0);
	this->ScaleGlobal(1, -1, 1);

	int biggerRange = 1;
	if (widthRange > heightRange)
	{
		biggerRange = widthRange;
	}
	else
	{
		biggerRange = heightRange;
	}

	ViewBoundaries(2 * widthRange, 2 * heightRange, -biggerRange, biggerRange);

	return true;
}

Vec4& View::GetRotHist()
{
	return rotHist;
}

bool View::Zoom(float& percentage)
{
	this->ViewBoundaries(this->width * percentage, this->height * percentage, this->near * percentage, this->far * percentage);
	return true;
}

void View::DrawAxisGizmo()
{
	// Draw a small axis indicator in the upper-right corner
	// Use only the rotation part of the camera transform (no translation/zoom)
	Mat4 inv = this->GetInverse();

	// Extract just the 3x3 rotation (ignore translation in column 3)
	// Project unit vectors for X, Y, Z axes
#ifdef FXCG50
	int cx = gRenderer->SCREEN_WIDTH - 30;
	int cy = 25;
	int len = 20;
#else
	int cx = gRenderer->SCREEN_WIDTH - 14;
	int cy = 14;
	int len = 10;
#endif

	// X axis unit vector -> rotated
	int xx = (int)(inv(0,0) * len);
	int xy = (int)(inv(1,0) * len);

	// Y axis unit vector -> rotated (negated because screen Y is flipped)
	int yx = (int)(-inv(0,1) * len);
	int yy = (int)(-inv(1,1) * len);

	// Z axis unit vector -> rotated
	int zx = (int)(inv(0,2) * len);
	int zy = (int)(inv(1,2) * len);

	// Draw axis lines from center
	gRenderer->DrawLine(cx, cy, cx + xx, cy + xy, true);
	gRenderer->DrawLine(cx, cy, cx + yx, cy + yy, true);
	gRenderer->DrawLine(cx, cy, cx + zx, cy + zy, true);

	// Draw labels at the end of each axis
	gRenderer->PrintTextMini(cx + xx + 1, cy + xy - 2, "X", true);
	gRenderer->PrintTextMini(cx + yx + 1, cy + yy - 2, "Y", true);
	gRenderer->PrintTextMini(cx + zx + 1, cy + zy - 2, "Z", true);
}

void View::GetScreenToWorldXY(float &rightX, float &rightY, float &upX, float &upY)
{
	// The inverse matrix maps world -> screen.
	// Row 0 of inv: (inv(0,0), inv(0,1), inv(0,2)) = how world X,Y,Z map to screen X
	// Row 1 of inv: (inv(1,0), inv(1,1), inv(1,2)) = how world X,Y,Z map to screen Y
	//
	// We want the reverse: screen directions -> world XY (ignoring Z).
	// Screen-right = +screen_x. The world X,Y components that produce screen_x
	// are inv(0,0) for world X and inv(0,1) for world Y (with Y negated for screen flip).
	// We just need to reverse this mapping for the XY plane.
	//
	// Simpler approach: use the gizmo's projected X and Y axis directions on screen,
	// then invert that 2x2 mapping.
	Mat4 inv = this->GetInverse();

	// Screen projection of world X-axis unit vector
	float ax = inv(0, 0);
	float ay = inv(1, 0);

	// Screen projection of world Y-axis unit vector (negated Y for screen coords)
	float bx = -inv(0, 1);
	float by = -inv(1, 1);

	// Invert the 2x2 matrix [ax bx; ay by] to get world from screen
	float det = ax * by - bx * ay;
	if (det == 0.0f) det = 0.001f; // avoid division by zero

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
