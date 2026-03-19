#ifndef VIEW_H
#define VIEW_H

#include "Object.h"
#include "VWindow.h"
#include "Renderer.h"
#include "Triangle.h"

class View : public Object
{
	Mat4 OrthMat;
	Mat4 viewProjMat;   // cached OrthMat * InverseMat
	bool viewProjDirty;
	Vec4 rotHist;
	Renderer * gRenderer;
	VWindow * viewWindow;

	float width;
	float height;
	float near;
	float far;

	const Mat4& GetViewProj();
public:
	View(Renderer* origRenderer, VWindow * origViewWindow);

	bool RotateGlobal(const float& angdX, const float& angdY, const float& angdZ);

	Vec4 TransformationCoor(const Vec4& vec1);

	Vec4 Project3Dto2D(const Vec4& vec1);
	Vec4 OrthProject(const Vec4& vec1);

	void DrawLine3D(float x1, float y1, float z1, float x2, float y2, float z2, bool inBlack = true);

	bool ViewBoundaries(const float& width, const float& height, const float& near, const float& far);

	bool Reset(int widthRange = 10, int heightRange = 10);

	Vec4& GetRotHist();

	bool Zoom(float& percentage);

	void DrawAxisGizmo();

	// Get world XY movement for screen-space right/up directions
	// screenRight: world (dx, dy) when moving right on screen
	// screenUp: world (dx, dy) when moving up on screen
	void GetScreenToWorldXY(float &rightX, float &rightY, float &upX, float &upY);
};

#endif //VIEW_H
