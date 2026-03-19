#include "GrapherOverlay.h"
#include "ftoa.h"

void GrapherOverlay::DrawCoor()
{
	char s[20];
	char num[16];

	ftoa(num, TraceLoc.x);
	sprintf(s, "x=%s", num);
	gRenderer->PrintTextMini(0, 0, s, 0);

	ftoa(num, TraceLoc.y);
	sprintf(s, "y=%s", num);
	gRenderer->PrintTextMini(40, 0, s, 0);

	ftoa(num, TraceLoc.z);
	sprintf(s, "z=%s", num);
	gRenderer->PrintTextMini(80, 0, s, 0);
}

void GrapherOverlay::DrawCurser(int x, int y)
{
	int width = 3;
	int thick = 1;
	//top
	this->gRenderer->DrawLine(x - thick, y - thick, x - thick, y - width);
	this->gRenderer->DrawLine(x - thick, y - width, x + thick, y - width);
	this->gRenderer->DrawLine(x + thick, y - width, x + thick, y - thick);

	//right
	this->gRenderer->DrawLine(x + thick, y - thick, x + width, y - thick);
	this->gRenderer->DrawLine(x + width, y - thick, x + width, y + thick);
	this->gRenderer->DrawLine(x + width, y + thick, x + thick, y + thick);

	//bottom
	this->gRenderer->DrawLine(x - thick, y + thick, x - thick, y + width);
	this->gRenderer->DrawLine(x - thick, y + width, x + thick, y + width);
	this->gRenderer->DrawLine(x + thick, y + width, x + thick, y + thick);

	//left
	this->gRenderer->DrawLine(x - thick, y - thick, x - width, y - thick);
	this->gRenderer->DrawLine(x - width, y - thick, x - width, y + thick);
	this->gRenderer->DrawLine(x - width, y + thick, x - thick, y + thick);

	//fill in white spaces
	this->gRenderer->DrawLine(x, y - 2, x, y + 2, false);
	this->gRenderer->DrawLine(x - 2, y, x + 2, y, false);

	//dot in centre
	this->gRenderer->DrawLine(x, y, x, y);

}

void GrapherOverlay::DrawAxes()
{
	float xMin = ViewWindow->GetSettings().xMin;
	float yMin = ViewWindow->GetSettings().yMin;
	float zMin = 0.0;

	float xMax = ViewWindow->GetSettings().xMax;
	float yMax = ViewWindow->GetSettings().yMax;

	float disX = xMax - xMin;
	float disY = yMax - yMin;

	float disZ = (disX + disY) / 2.0;

	float borderMargin = 0.1;
	float axisLen = 0.4;

	float xOrig = xMin - (borderMargin * disX);
	float yOrig = yMin - (borderMargin * disY);
	float zOrig = zMin;

	//x axis
	cam->DrawLine3D(xOrig, yOrig, zOrig, xOrig + axisLen * disX, yOrig, zOrig, true);

	//y axis
	cam->DrawLine3D(xOrig, yOrig, zOrig, xOrig, yOrig + axisLen * disY, zOrig, true);

	//z axis
	cam->DrawLine3D(xOrig, yOrig, zOrig, xOrig, yOrig, zOrig + (axisLen * 1.5) * disZ, true);

	//write letters
	Vec4 Pos(xOrig + axisLen * disX, yOrig, zOrig);
	Vec4 Pix = cam->Project3Dto2D(Pos);
	gRenderer->PrintTextMini(Pix.x, Pix.y, "x", 0);

	Pos.SetValues(xOrig, yOrig + axisLen * disY, zOrig);
	Pix = cam->Project3Dto2D(Pos);
	gRenderer->PrintTextMini(Pix.x, Pix.y, "y", 0);

	Pos.SetValues(xOrig, yOrig, zOrig + (axisLen * 1.5) * disZ);
	Pix = cam->Project3Dto2D(Pos);
	gRenderer->PrintTextMini(Pix.x, Pix.y, "z", 0);
}

void GrapherOverlay::reset()
{
	if (!this->func)
	{
		uString::ErrorPrint("func for override interface has not been set");
		return;
	}

	TraceLoc.x = (this->func->GetUpperBoundary().x + this->func->GetLowerBoundary().x) / 2.0f;
	TraceLoc.y = (this->func->GetUpperBoundary().y + this->func->GetLowerBoundary().y) / 2.0f;
}

GrapherOverlay::GrapherOverlay(Renderer* mGRenderer, View * mCam, VWindow * origViewWindow)
{
	this->gRenderer = mGRenderer;
	UIMode = NONE;

#ifdef FXCG50
	int btnW = 66;
	int btnY = 224 - 14;
#else
	int btnW = 21;
	int btnY = 7 * 8;
#endif
	this->TraceBtn.SetPos(btnW * 0, btnY);
	this->TraceBtn.SetText("Trce");
	this->TraceBtn.SetTrigger(KEY_F1);

	TraceLoc.x = 0.0f;
	TraceLoc.y = 0.0f;
	TraceLoc.z = 0.0f;

	this->AutoZoom.SetPos(btnW * 1, btnY);
	this->AutoZoom.SetText("Auto");

	this->EscBtn.SetPos(btnW * 5, btnY);
	this->EscBtn.SetText("Esc");

	this->func = NULL;
	cam = mCam;
	ViewWindow = origViewWindow;
}

bool GrapherOverlay::InputFromGrapherOverlay()
{
	return UIMode != NONE;
}

bool GrapherOverlay::Input(key_event_t *ev, Function * functions[])
{
	if (UIMode == NONE)
	{
		if(TraceBtn.HandleEvent(ev))
		{
			UIMode = TRACER;
			this->func = functions[0];
			reset();
		}
	}
	else if (UIMode == TRACER)
	{
		float xRange = func->GetUpperBoundary().x - func->GetLowerBoundary().x;
		float yRange = func->GetUpperBoundary().y - func->GetLowerBoundary().y;
		float step = (xRange + yRange) / 100.0f;

		// Get screen-to-world mapping so arrows move in screen directions
		float rightX, rightY, upX, upY;
		cam->GetScreenToWorldXY(rightX, rightY, upX, upY);

		switch (ev->key)
		{
		case KEY_RIGHT:
			TraceLoc.x += rightX * step;
			TraceLoc.y += rightY * step;
			break;

		case KEY_LEFT:
			TraceLoc.x -= rightX * step;
			TraceLoc.y -= rightY * step;
			break;

		case KEY_UP:
			TraceLoc.x += upX * step;
			TraceLoc.y += upY * step;
			break;
		case KEY_DOWN:
			TraceLoc.x -= upX * step;
			TraceLoc.y -= upY * step;
			break;
		case KEY_EXIT:
		case KEY_F6:
			UIMode = NONE;
			break;
		}
	}
	return true;
}

bool GrapherOverlay::Proccess()
{
	if (UIMode == TRACER)
	{
		if (TraceLoc.x < func->GetLowerBoundary().x)
		{
			TraceLoc.x = func->GetLowerBoundary().x;
		}
		else if (TraceLoc.x > func->GetUpperBoundary().x)
		{
			TraceLoc.x = func->GetUpperBoundary().x;
		}

		if (TraceLoc.y < func->GetLowerBoundary().y)
		{
			TraceLoc.y = func->GetLowerBoundary().y;
		}
		else if (TraceLoc.y > func->GetUpperBoundary().y)
		{
			TraceLoc.y = func->GetUpperBoundary().y;
		}

		int eCode = 0;
		float result = 0.0;
		result = Evaluate::Eval(func->GetEquation(), TraceLoc.x, TraceLoc.y, &eCode);

		TraceLoc.z = result;

		PixelsLoc = cam->Project3Dto2D(TraceLoc);
	}
	return true;
}


void GrapherOverlay::Display()
{

	// Old in-graph axes replaced by gizmo in View::DrawAxisGizmo()
	// if (ViewWindow->GetSettings().DisplayAxes == true)
	// {
	// 	DrawAxes();
	// }

	if (UIMode == TRACER)
	{
		this->DrawCurser(PixelsLoc.x, PixelsLoc.y);
		DrawCoor();
		EscBtn.Render(gRenderer);
	}
	else
	{
		TraceBtn.Render(gRenderer);
		AutoZoom.Render(gRenderer);
	}
}
