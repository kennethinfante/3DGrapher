#include "VWindow.h"
#include "ftoa.h"

bool VWindow::PrintSetting(int value, const uString& title)
{
	char s[20];
#ifdef FXCG50
	int rowH = 28;
	int labelX = 0;
	int valueX = 100;
#else
	int rowH = 8;
	int labelX = 0;
	int valueX = 35;
#endif
	int y = (this->counter + 1) * rowH;
	gRenderer->PrintTextXY(labelX, y, title, this->curserPos == this->counter + this->FirstSettingsNum);
	sprintf(s, "%d", value);
	gRenderer->PrintTextXY(valueX, y, s, this->curserPos == this->counter + this->FirstSettingsNum);
	this->counter++;

#ifdef FXCG50
	const int MAXNUMOFSETTINGS = 7;
#else
	const int MAXNUMOFSETTINGS = 6;
#endif
	if (this->counter >= MAXNUMOFSETTINGS)
	{
		return false;
	}
	return true;
}

bool VWindow::PrintSetting(float value, const uString& title)
{
	char s[20];
#ifdef FXCG50
	int rowH = 28;
	int labelX = 0;
	int valueX = 100;
#else
	int rowH = 8;
	int labelX = 0;
	int valueX = 35;
#endif
	int y = (this->counter + 1) * rowH;
	gRenderer->PrintTextXY(labelX, y, title, this->curserPos == this->counter + this->FirstSettingsNum);
	ftoa(s, value);
	gRenderer->PrintTextXY(valueX, y, s, this->curserPos == this->counter + this->FirstSettingsNum);
	this->counter++;

#ifdef FXCG50
	const int MAXNUMOFSETTINGS = 7;
#else
	const int MAXNUMOFSETTINGS = 6;
#endif
	if (this->counter >= MAXNUMOFSETTINGS)
	{
		return false;
	}
	return true;
}

bool VWindow::PrintSetting(bool value, const uString& title)
{
	char s[20];
#ifdef FXCG50
	int rowH = 28;
	int labelX = 0;
	int valueX = 100;
#else
	int rowH = 8;
	int labelX = 0;
	int valueX = 35;
#endif
	int y = (this->counter + 1) * rowH;
	gRenderer->PrintTextXY(labelX, y, title, this->curserPos == this->counter + this->FirstSettingsNum);

	if (value)
	{
		sprintf(s, "True");
	}
	else
	{
		sprintf(s, "False");
	}
	gRenderer->PrintTextXY(valueX, y, s, this->curserPos == this->counter + this->FirstSettingsNum);
	this->counter++;

#ifdef FXCG50
	const int MAXNUMOFSETTINGS = 7;
#else
	const int MAXNUMOFSETTINGS = 6;
#endif
	if (this->counter >= MAXNUMOFSETTINGS)
	{
		return false;
	}
	return true;
}

void VWindow::DrawSettings()
{
#ifdef FXCG50
	int rowH = 28;
	int maxVisible = 7;
	int colonX = 90;
	int boxRight = 395;
#else
	int rowH = 8;
	int maxVisible = 6;
	int colonX = 6 * 5;
	int boxRight = 127;
#endif
	int yPos = (curserPos - FirstSettingsNum + 1) * rowH;
	gRenderer->DrawBox(0, yPos, boxRight, yPos + rowH, 0);

	for (int i = 0; i < maxVisible; i++)
	{
		gRenderer->PrintTextXY(colonX, (i + 1) * rowH, ":", curserPos == FirstSettingsNum + i);
	}

	this->counter = 0;

	switch (FirstSettingsNum)
	{
	case 0:
		if (!PrintSetting(grapherSettings.xMin, "Xmin"))
		{
			break;
		}

	case 1:
		if (!PrintSetting(grapherSettings.xMax, "Xmax"))
		{
			break;
		}

	case 2:
		if (!PrintSetting(grapherSettings.yMin, "Ymin"))
		{
			break;
		}

	case 3:
		if (!PrintSetting(grapherSettings.yMax, "Ymax"))
		{
			break;
		}

	case 4:
		if (!PrintSetting(grapherSettings.xGridRes, "XRes"))
		{
			break;
		}

	case 5:
		if (!PrintSetting(grapherSettings.yGridRes, "YRes"))
		{
			break;
		}

	case 6:
		if (!PrintSetting(grapherSettings.xScaling, "XScal"))
		{
			break;
		}

	case 7:
		if (!PrintSetting(grapherSettings.yScaling, "YScal"))
		{
			break;
		}
	case 8:
		if (!PrintSetting(grapherSettings.zScaling, "ZScal"))
		{
			break;
		}

	case 9:
		if (!PrintSetting(grapherSettings.yawAngle, "Yaw"))
		{
			break;
		}

	case 10:
		if (!PrintSetting(grapherSettings.pitchAngle, "Pitch"))
		{
			break;
		}
	case 11:
		if (!PrintSetting(grapherSettings.xCameraPos, "Xcam"))
		{
			break;
		}
	case 12:
		if (!PrintSetting(grapherSettings.yCameraPos, "Ycam"))
		{
			break;
		}
	case 13:
		if (!PrintSetting(grapherSettings.zCameraPos, "Zcam"))
		{
			break;
		}
	case 14:
		if (!PrintSetting(grapherSettings.useTriangleMesh, "Ngon"))
		{
			break;
		}
	case 15:
		if (!PrintSetting(grapherSettings.SolidMesh, "Solid"))
		{
			break;
		}
	case 16:
		if (!PrintSetting(grapherSettings.DisplayAxes, "Axes"))
		{
			break;
		}
	}
}

uString VWindow::TextInput(key_event_t *ev)
{
	uString text = this->GetCurrentDataString();

	Point TL;
#ifdef FXCG50
	TL.x = 100;
#else
	TL.x = 35;
#endif
	TL.y = this->GetCurserYPos();

	Point BR;
#ifdef FXCG50
	BR.x = 395;
	BR.y = TL.y + 28;
#else
	BR.x = 127;
	BR.y = TL.y + 8;
#endif

	EditTextState EditText(this->gRenderer);

	if (!(ev->key == KEY_RIGHT))
	{
		text = "";
	}

	EditText.LoadTextAndPos(text, TL, BR);

	EditText.proccessAInput(ev);

	bool mContinue = true;
	while (mContinue == true)
	{
		EditText.Proccess();
		EditText.Display();
		mContinue = EditText.Input();
	}

	return EditText.GetText();
}


bool VWindow::setCurrentValue(uString sValue)
{
	if (sValue.GetLen() <= 0)
	{
		return false;
	}

	switch (this->curserPos)
	{
	case 0:
		grapherSettings.xMin = uString::ConvertToFloat(sValue);
		break;
	case 1:
		grapherSettings.xMax = uString::ConvertToFloat(sValue);
		break;
	case 2:
		grapherSettings.yMin = uString::ConvertToFloat(sValue);
		break;
	case 3:
		grapherSettings.yMax = uString::ConvertToFloat(sValue);
		break;
	case 4:
		grapherSettings.xGridRes = uString::ConvertToInt(sValue);
		break;
	case 5:
		grapherSettings.yGridRes = uString::ConvertToInt(sValue);
		break;
	case 6:
		grapherSettings.xScaling = uString::ConvertToFloat(sValue);
		break;
	case 7:
		grapherSettings.yScaling = uString::ConvertToFloat(sValue);
		break;
	case 8:
		grapherSettings.zScaling = uString::ConvertToFloat(sValue);
		break;
	case 9:
		grapherSettings.yawAngle = uString::ConvertToFloat(sValue);
		break;
	case 10:
		grapherSettings.pitchAngle = uString::ConvertToFloat(sValue);
		break;
	case 11:
		grapherSettings.xCameraPos = uString::ConvertToFloat(sValue);
		break;
	case 12:
		grapherSettings.yCameraPos = uString::ConvertToFloat(sValue);
		break;
	case 13:
		grapherSettings.zCameraPos = uString::ConvertToFloat(sValue);
		break;
	case 14:
		grapherSettings.useTriangleMesh = uString::ConvertToInt(sValue);
		break;
	case 15:
		grapherSettings.SolidMesh = uString::ConvertToInt(sValue);
		break;
	case 16:
		grapherSettings.DisplayAxes = uString::ConvertToInt(sValue);
	}

	return true;
}

bool VWindow::VWindowChecks()
{
	if (grapherSettings.xMin >= grapherSettings.xMax)
	{
		uString::ErrorPrint("Xmin has to be below Xmax");
		return false;
	}
	else if (grapherSettings.yMin >= grapherSettings.yMax)
	{
		uString::ErrorPrint("Ymin has to be below Ymax");
	}
	else if (grapherSettings.xGridRes < 1)
	{
		uString::ErrorPrint("Xres must be greater than 0");
	}
	else if (grapherSettings.xGridRes > 50)
	{
		uString::ErrorPrint("Xres value is too high");
	}
	else if (grapherSettings.yGridRes < 1)
	{
		uString::ErrorPrint("Yres must be greater than 0");
	}
	else if (grapherSettings.yGridRes > 50)
	{
		uString::ErrorPrint("Yres value is too high");
	}
	else
	{
		return true;
	}

	return false;
}


VWindow::VWindow(Renderer* gRenderer) : GameStatus(gRenderer, VWINDOW)
{
	grapherSettings.xMin = -3.0;
	grapherSettings.xMax = 3.0;
#ifdef FXCG50
	grapherSettings.xGridRes = 15;
#else
	grapherSettings.xGridRes = 10;
#endif
	grapherSettings.yMin = -3.0;
	grapherSettings.yMax = 3.0;
#ifdef FXCG50
	grapherSettings.yGridRes = 15;
#else
	grapherSettings.yGridRes = 10;
#endif

	grapherSettings.zMin = -3.0;
	grapherSettings.zMax = 3.0;

	grapherSettings.xScaling = 1.0;
	grapherSettings.yScaling = 1.0;
	grapherSettings.zScaling = 1.0;

	// grapherSettings.yawAngle = 45.0;
	// grapherSettings.pitchAngle = 35.0;  // ~arctan(1/sqrt(2)) for isometric view
	grapherSettings.yawAngle = -135.0;
	grapherSettings.pitchAngle = 0.0;

	grapherSettings.xCameraPos = 0.0;
	grapherSettings.yCameraPos = 0.0;
	grapherSettings.zCameraPos = 0.0;

	grapherSettings.useTriangleMesh = true;
#ifdef FXCG50
	grapherSettings.SolidMesh = true;
#else
	grapherSettings.SolidMesh = false;
#endif
	grapherSettings.DisplayAxes = true;

	curserPos = 0;
	NUMSETTINGS = 17;
	FirstSettingsNum = 0;
}


bool VWindow::Input()
{
	key_event_t ev = getkey();

	switch (ev.key)
	{
	case KEY_EXIT:
		if (this->VWindowChecks())
		{
			this->nextState = MAINMENU;
			return false;
		}
		break;
	case KEY_RIGHT:
	{
		uString text = TextInput(&ev);
		setCurrentValue(text);
		break;
	}

	case KEY_LEFT:
		break;

	case KEY_UP:
	{
		curserPos--;
		break;
	}
	case KEY_DOWN:
	{
		curserPos++;
		break;
	}
	default:
	{
		uString text = TextInput(&ev);
		setCurrentValue(text);
		break;
	}
	}
	return true;
}

bool VWindow::Proccess()
{
	if (curserPos < 0)
	{
		curserPos = 0;
	}
	else if (curserPos >= NUMSETTINGS)
	{
		curserPos = NUMSETTINGS - 1;
	}

	if (curserPos - 2 > 0)
	{
		if (curserPos + 3 >= NUMSETTINGS)
		{
			FirstSettingsNum = NUMSETTINGS - 6;
		}
		else
		{
			FirstSettingsNum = curserPos - 2;
		}
	}
	else
	{
		FirstSettingsNum = 0;
	}

	return true;
}

void VWindow::Display()
{
	gRenderer->ClearScreen();
	uString title = "View Window";
	gRenderer->PrintTextXY(0, 0, title, 0);
	this->DrawSettings();
	gRenderer->UpdateScreen();
}


Settings& VWindow::GetSettings()
{
	return grapherSettings;
}

int VWindow::GetCurserYPos()
{
#ifdef FXCG50
	int rowH = 28;
#else
	int rowH = 8;
#endif
	return rowH * (this->curserPos - this->FirstSettingsNum + 1);
}

uString VWindow::GetCurrentDataString()
{
	char s[20];
	switch (this->curserPos)
	{
	case 0:  ftoa(s, grapherSettings.xMin); return s;
	case 1:  ftoa(s, grapherSettings.xMax); return s;
	case 2:  ftoa(s, grapherSettings.yMin); return s;
	case 3:  ftoa(s, grapherSettings.yMax); return s;
	case 4:  sprintf(s, "%d", grapherSettings.xGridRes); return s;
	case 5:  sprintf(s, "%d", grapherSettings.yGridRes); return s;
	case 6:  ftoa(s, grapherSettings.xScaling); return s;
	case 7:  ftoa(s, grapherSettings.yScaling); return s;
	case 8:  ftoa(s, grapherSettings.zScaling); return s;
	case 9:  ftoa(s, grapherSettings.yawAngle); return s;
	case 10: ftoa(s, grapherSettings.pitchAngle); return s;
	case 11: ftoa(s, grapherSettings.xCameraPos); return s;
	case 12: ftoa(s, grapherSettings.yCameraPos); return s;
	case 13: ftoa(s, grapherSettings.zCameraPos); return s;
	case 14: sprintf(s, "%d", grapherSettings.useTriangleMesh); return s;
	case 15: sprintf(s, "%d", grapherSettings.SolidMesh); return s;
	case 16: sprintf(s, "%d", grapherSettings.DisplayAxes); return s;
	default: return "";
	}
}
