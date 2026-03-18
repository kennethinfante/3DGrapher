#ifndef VWINDOW_H
#define VWINDOW_H

#include "GameStatus.h"
#include "uString.h"
#include "EditTextState.h"
#include <gint/keyboard.h>

struct Settings
{
	float xMin;
	float xMax;
	float yMin;
	float yMax;
	float zMin;
	float zMax;

	int xGridRes;
	int yGridRes;

	float xScaling;
	float yScaling;
	float zScaling;

	float yawAngle;
	float pitchAngle;

	float xCameraPos;
	float yCameraPos;
	float zCameraPos;

	bool useTriangleMesh;
	bool SolidMesh;
	bool DisplayAxes;
};


class VWindow : public GameStatus
{
	Settings grapherSettings;
	int curserPos;

	int NUMSETTINGS;
	int FirstSettingsNum;
	int counter;
	bool PrintSetting(int value, const uString& title);
	bool PrintSetting(float value, const uString& title);
	bool PrintSetting(bool value, const uString& title);
	void DrawSettings();

	uString TextInput(key_event_t *ev);

	bool setCurrentValue(uString sValue);
	bool VWindowChecks();

public:
	VWindow(Renderer* gRenderer);

	bool Input();
	bool Proccess();
	void Display();

	Settings& GetSettings();

	int GetCurserYPos();

	uString GetCurrentDataString();
};

#endif
