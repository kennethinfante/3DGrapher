#include "Grapher.h"

#ifdef FXCG50
// Colors for each function (Z1-Z6) on CG50
static const int funcColors[6] = {
	C_BLUE,                  // Z1
	C_RED,                   // Z2
	C_GREEN,                 // Z3
	C_RGB(255, 165, 0),      // Z4 orange
	C_RGB(128, 0, 128),      // Z5 purple
	C_RGB(0, 128, 128)       // Z6 teal
};
#endif

Grapher::Grapher(Renderer* origRenderer, VWindow * origViewWindow) : GameStatus(origRenderer, GRAPHER), cam(origRenderer, origViewWindow), UIOverlay(origRenderer, &cam, origViewWindow), projectionDirty(true)
{
	this->ViewWindow = origViewWindow;
}

bool Grapher::LoadFunctions(Function equation[6])
{
	//work out if there is enough memory on calculator
	int spaceRequired = 0;
	for (int i = 0; i < 6; i++)
	{
		if (equation[i].IsDrawable())
		{
			spaceRequired += equation[i].CalculateSpaceRequired(ViewWindow->GetSettings().xGridRes, ViewWindow->GetSettings().yGridRes);
		}
	}

#ifdef FXCG50
	int freeBytes = 200000;  // CG50 has ~512KB RAM
#else
	int freeBytes = 17928;
#endif
	int memoryUseSoFar = 0;
	freeBytes = freeBytes - memoryUseSoFar;

	if (spaceRequired >= freeBytes)
	{
		char s[50];
		sprintf(s, "space required is: %d Space avaliable: %d", spaceRequired, freeBytes);
		uString::ErrorPrint(s);

		for (int i = 0; i < 6; i++)
		{
			equation[i].SetDrawable(false);
			equation[i].ClearGrid();
		}
	}

	//update the grids for each function
	int minX = ViewWindow->GetSettings().xMin;
	int minY = ViewWindow->GetSettings().yMin;
	int minZ = ViewWindow->GetSettings().zMin;
	Vec4 min(minX, minY, minZ);

	int maxX = ViewWindow->GetSettings().xMax;
	int maxY = ViewWindow->GetSettings().yMax;
	int maxZ = ViewWindow->GetSettings().zMax;
	Vec4 max(maxX, maxY, maxZ);

	for (int i = 0; i < 6; i++)
	{
		if (equation[i].IsDrawable())
		{
			if (equation[i].SetGridRes(ViewWindow->GetSettings().xGridRes, ViewWindow->GetSettings().yGridRes) == false)
			{
				equation[i].SetDrawable(false);
			}
			else
			{
				equation[i].UpdateGrid(min, max);
			}
		}
	}


	for (int i = 0; i < 6; i++)
	{
		this->func[i] = &equation[i];
	}

	this->Reset();
	projectionDirty = true;

	return true;
}

bool Grapher::Reset()
{
	float xMin = this->ViewWindow->GetSettings().xMin;
	float xMax = this->ViewWindow->GetSettings().xMax;
	float xRange = xMax - xMin;

	float yMin = this->ViewWindow->GetSettings().yMin;
	float yMax = this->ViewWindow->GetSettings().yMax;
	float yRange = yMax - yMin;

	float biggerRange = 1;
	if (xRange > yRange)
	{
		biggerRange = xRange;
	}
	else
	{
		biggerRange = yRange;
	}

	cam.Reset(biggerRange, biggerRange);

	// Zoom out so the graph fits comfortably on screen
#ifdef FXCG50
	float zoomOut = 1.7;
#else
	float zoomOut = 1.5;
#endif
	cam.Zoom(zoomOut);

	float yaw = this->ViewWindow->GetSettings().yawAngle;
	float pitch = this->ViewWindow->GetSettings().pitchAngle;

	cam.RotateGlobal(pitch, 0, yaw);

	float xPos = this->ViewWindow->GetSettings().xCameraPos;
	float yPos = this->ViewWindow->GetSettings().yCameraPos;
	float zPos = this->ViewWindow->GetSettings().zCameraPos;

	cam.TranslationGlobal(xPos, yPos, zPos);

	return true;
}

bool Grapher::AutoZoom()
{
	float xMin = this->ViewWindow->GetSettings().xMin;
	float xMax = this->ViewWindow->GetSettings().xMax;
	float xRange = xMax - xMin;

	float yMin = this->ViewWindow->GetSettings().yMin;
	float yMax = this->ViewWindow->GetSettings().yMax;
	float yRange = yMax - yMin;

	float biggerRange = 1;
	if (xRange > yRange)
	{
		biggerRange = xRange;
	}
	else
	{
		biggerRange = yRange;
	}

	ViewWindow->GetSettings().xScaling = biggerRange / xRange;
	ViewWindow->GetSettings().yScaling = biggerRange / yRange;

	cam.Reset(biggerRange, biggerRange);

	int drawableFunc = -1;
	for (int i = 0; i < 6; i++)
	{
		if (func[i]->IsDrawable())
		{
			drawableFunc = i;
			break;
		}
	}

	if (drawableFunc >= 0)
	{
		float largestZ = func[drawableFunc]->GetObject().GetVertex(0).z;
		float miniumZ = func[drawableFunc]->GetObject().GetVertex(0).z;
		float totalZ = 0.0;
		int resCount = 0;
		for (int i = 0; i < 6; i++)
		{
			if (func[i]->IsDrawable())
			{
				for (int x = 0; x < ViewWindow->GetSettings().xGridRes; x++)
				{
					for (int y = 0; y < ViewWindow->GetSettings().yGridRes; y++)
					{
						int vertexNum = func[i]->GetGrid(x, y);
						float zTest = func[i]->GetObject().GetVertex(vertexNum).z;

						totalZ += zTest;
						resCount += 1;

						if (zTest > largestZ)
						{
							largestZ = zTest;
						}
						if (zTest < miniumZ)
						{
							miniumZ = zTest;
						}
					}
				}
			}
		}

		if (largestZ != miniumZ)
		{
			ViewWindow->GetSettings().zScaling = biggerRange / (largestZ - miniumZ);
		}

		if (resCount != 0)
		{
			float averageZ = totalZ / float(resCount);
			ViewWindow->GetSettings().zCameraPos = averageZ * ViewWindow->GetSettings().zScaling;
			cam.TranslationGlobal(0, 0, ViewWindow->GetSettings().zCameraPos);
		}
	}

	float yaw = this->ViewWindow->GetSettings().yawAngle;
	float pitch = this->ViewWindow->GetSettings().pitchAngle;

	cam.RotateGlobal(pitch, 0, yaw);

	float xPos = 0;
	float yPos = 0;
	float zPos = 0;

	cam.TranslationGlobal(xPos, yPos, zPos);

	return true;
}

bool Grapher::Input()
{
// #ifdef FXCG50
// 	// CG50: Instant first press, fast repeat when held
// 	keydev_set_standard_repeats(keydev_std(), 150000, 50000);  // 150ms initial, 50ms repeat
// 	key_event_t ev = getkey_opt(GETKEY_REP_ALL, NULL);

// 	UIOverlay.Input(&ev, func);
// 	if (UIOverlay.InputFromGrapherOverlay())
// 		return true;

// 	{
// 		bool cameraMoved = true;
// 		switch (ev.key)
// 		{
// 		case KEY_RIGHT:
// 			cam.RotateGlobal(0, 0, 5);
// 			break;
// 		case KEY_LEFT:
// 			cam.RotateGlobal(0, 0, -5);
// 			break;

// 		case KEY_UP:
// 		{
// 			float zAng = cam.GetRotHist()(2) * (3.14159265 / 180.0);
// 			cam.RotateGlobal(-5 * cos(zAng), -5 * sin(zAng), 0);
// 			break;
// 		}
// 		case KEY_DOWN:
// 		{
// 			float zAng = cam.GetRotHist()(2) * (3.14159265 / 180.0);
// 			cam.RotateGlobal(5 * cos(zAng), 5 * sin(zAng), 0);
// 			break;
// 		}

// 		case KEY_8:   cam.TranslationLocal(0, -0.5, 0); break;
// 		case KEY_2:   cam.TranslationLocal(0, 0.5, 0); break;
// 		case KEY_4:   cam.TranslationLocal(-0.5, 0, 0); break;
// 		case KEY_6:   cam.TranslationLocal(0.5, 0, 0); break;

// 		case KEY_ADD: { float p = 0.95; cam.Zoom(p); break; }
// 		case KEY_SUB: { float p = 1.05; cam.Zoom(p); break; }

// 		case KEY_F2:
// 			this->AutoZoom();
// 			break;

// 		case KEY_EXIT:
// 			this->nextState = MAINMENU;
// 			return false;

// 		default:
// 			cameraMoved = false;
// 			break;
// 		}

// 		if (cameraMoved)
// 			projectionDirty = true;
// 	}

// 	return true;

// #else
// fx-9750GIII: Blocking input (one action per keypress)
key_event_t ev = getkey();

//first see if a UI event has occured
UIOverlay.Input(&ev, func);

if (!UIOverlay.InputFromGrapherOverlay())
{
    bool cameraMoved = true;
    switch (ev.key)
    {
    case KEY_RIGHT:
    {
        // Flip yaw direction when viewing from below the XY plane
        // (like watching a clock from behind — compensate so RIGHT
        // always appears counterclockwise on screen)
        float flip = cam.GetInverse()(1,2) >= 0 ? -1.0f : 1.0f;
        cam.RotateGlobal(0, 0, -5 * flip);
        break;
    }
    case KEY_LEFT:
    {
        float flip = cam.GetInverse()(1,2) >= 0 ? -1.0f : 1.0f;
        cam.RotateGlobal(0, 0, 5 * flip);
        break;
    }

    case KEY_UP:
    {
        // Extract effective yaw directly from the matrix instead of rotHist
        // atan2(TransMat(1,0), TransMat(0,0)) gives the true yaw, no drift
        Mat4& m = cam.GetMat();
        float zAng = atan2(m(1,0), m(0,0));
        cam.RotateGlobal(5 * cos(zAng), 5 * sin(zAng), 0);
        break;
    }
    case KEY_DOWN:
    {
        Mat4& m = cam.GetMat();
        float zAng = atan2(m(1,0), m(0,0));
        cam.RotateGlobal(-5 * cos(zAng), -5 * sin(zAng), 0);
        break;
    }

    //up
    case KEY_8:
        cam.TranslationLocal(0, -0.5, 0);
        break;

    //down
    case KEY_2:
        cam.TranslationLocal(0, 0.5, 0);
        break;

    //left
    case KEY_4:
        cam.TranslationLocal(-0.5, 0, 0);
        break;

    //right
    case KEY_6:
        cam.TranslationLocal(0.5, 0, 0);
        break;

    case KEY_ADD:
    {
        float per = 0.95;
        cam.Zoom(per);
        break;
    }

    case KEY_SUB:
    {
        float per = 1.05;
        cam.Zoom(per);
        break;
    }
    case KEY_F2:
        this->AutoZoom();
        break;

    case KEY_EXIT:
    {
        this->nextState = MAINMENU;
        return false;
    }

    default:
        cameraMoved = false;
        break;
    }

    if (cameraMoved)
    {
        projectionDirty = true;
        clearevents();
    }
}
return true;
// #endif
}

bool Grapher::Proccess()
{
	if (!UIOverlay.InputFromGrapherOverlay())
	{
		if (projectionDirty)
		{
			for (int j = 0; j < 6; j++)
			{
				if (func[j]->IsDrawable())
				{
					for (int i = 0; i < func[j]->GetObject().GetPixelstCount(); i++)
					{
						Vec4 Vertex = func[j]->GetObject().GetVertex(i);
						func[j]->GetObject().GetPixel(i) = cam.Project3Dto2D(Vertex);
					}
				}
			}
			projectionDirty = false;
		}
	}
	else
	{
		UIOverlay.Proccess();
	}

	return true;
}

void Grapher::Display()
{
	gRenderer->ClearScreen();

	const int screenW = gRenderer->SCREEN_WIDTH;
	const int screenH = gRenderer->SCREEN_HEIGHT;
	const int margin = screenW;
	const int maxX = screenW * 2;
	const int maxY = screenH * 3;
	bool useTriMesh = ViewWindow->GetSettings().useTriangleMesh;
	bool solidMesh = ViewWindow->GetSettings().SolidMesh;

#ifdef FXCG50
	// CG50: Collect all faces for Z-sorting, then draw with color
	struct SortFace {
		float z;
		int funcIdx;
		int faceIdx;
	};

	// Count total faces
	int totalFaces = 0;
	for (int i = 0; i < 6; i++)
		if (func[i]->IsDrawable())
			totalFaces += func[i]->GetObject().GetFaceCount();

	SortFace* faces = new SortFace[totalFaces];
	int faceCount = 0;

	for (int i = 0; i < 6; i++)
	{
		if (func[i]->IsDrawable())
		{
			Mesh& mObject = func[i]->GetObject();
			for (int index = 0; index < mObject.GetFaceCount(); index++)
			{
				Point A = mObject.GetPixel(mObject.GetIndice(index * 3 + 0));
				Point B = mObject.GetPixel(mObject.GetIndice(index * 3 + 1));
				Point C = mObject.GetPixel(mObject.GetIndice(index * 3 + 2));

				if (A.x < -margin || A.x > maxX || A.y < -margin || A.y > maxY ||
				    B.x < -margin || B.x > maxX || B.y < -margin || B.y > maxY ||
				    C.x < -margin || C.x > maxX || C.y < -margin || C.y > maxY)
					continue;

				faces[faceCount].z = (A.z + B.z + C.z) / 3.0f;
				faces[faceCount].funcIdx = i;
				faces[faceCount].faceIdx = index;
				faceCount++;
			}
		}
	}

	// Simple insertion sort (back-to-front, farthest first)
	for (int i = 1; i < faceCount; i++)
	{
		SortFace key = faces[i];
		int j = i - 1;
		while (j >= 0 && faces[j].z < key.z)
		{
			faces[j + 1] = faces[j];
			j--;
		}
		faces[j + 1] = key;
	}

	// Draw sorted faces with per-function colors
	for (int f = 0; f < faceCount; f++)
	{
		int i = faces[f].funcIdx;
		int index = faces[f].faceIdx;
		Mesh& mObject = func[i]->GetObject();
		int color = funcColors[i];

		Point A = mObject.GetPixel(mObject.GetIndice(index * 3 + 0));
		Point B = mObject.GetPixel(mObject.GetIndice(index * 3 + 1));
		Point C = mObject.GetPixel(mObject.GetIndice(index * 3 + 2));

		Triangle shape;
		shape.SetTriangle(A, B, C);
		Vec4 normalVec = shape.GetNormal();

		if (normalVec.z <= 0)
		{
			shape.DrawEdgesColor(gRenderer, color);
		}
		else
		{
			if (solidMesh)
			{
				shape.DrawSurfaceColor(gRenderer, color);
				shape.DrawEdgesColor(gRenderer, C_BLACK, true, true, !useTriMesh);
			}
			else
			{
				shape.DrawEdgesColor(gRenderer, color);
			}
		}
	}

	delete[] faces;

#else
	// fx-9750GIII: Draw immediately without sorting (RAM too limited)
	for (int i = 0; i < 6; i++)
	{
		if (func[i]->IsDrawable())
		{
			Mesh& mObject = func[i]->GetObject();

			for (int index = 0; index < mObject.GetFaceCount(); index++)
			{
				Point A = mObject.GetPixel(mObject.GetIndice(index * 3 + 0));
				Point B = mObject.GetPixel(mObject.GetIndice(index * 3 + 1));
				Point C = mObject.GetPixel(mObject.GetIndice(index * 3 + 2));

				if (A.x < -margin || A.x > maxX || A.y < -margin || A.y > maxY ||
				    B.x < -margin || B.x > maxX || B.y < -margin || B.y > maxY ||
				    C.x < -margin || C.x > maxX || C.y < -margin || C.y > maxY)
					continue;

				Triangle shape;
				shape.SetTriangle(A, B, C);
				Vec4 normalVec = shape.GetNormal();

				if (normalVec.z <= 0)
				{
					shape.DrawEdges(gRenderer, true, true, !useTriMesh, true);
				}
				else
				{
					if (solidMesh)
					{
						shape.DrawSurface(gRenderer);
						shape.DrawEdges(gRenderer, true, true, !useTriMesh, false);
					}
					else
					{
						shape.DrawEdges(gRenderer, true, true, !useTriMesh, true);
					}
				}
			}
		}
	}
#endif

	cam.DrawAxisGizmo();

#ifdef FXCG50
	// CG50: No labels needed — functions are distinguished by color
#else
	// fx: Show active equations at top-left (hide when trace is active)
	if (!UIOverlay.IsTraceActive())
	{
		int ey = 0;
		for (int i = 0; i < 6; i++)
		{
			if (func[i]->IsDrawable())
			{
				char label[24];
				const char *eq = (const char *)func[i]->GetEquation().GetText();
				sprintf(label, "Z%d=", i + 1);
				gRenderer->PrintTextMini(0, ey, label, 0);
				gRenderer->PrintTextMini(12, ey, eq, 0);
				ey += 7;
			}
		}
	}
#endif

	UIOverlay.Display();

	gRenderer->UpdateScreen();
}



Grapher::~Grapher()
{
}
