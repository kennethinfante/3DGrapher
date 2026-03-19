#include "Menu.h"

#ifdef FXCG50
#include <gint/display.h>
// Colors for each function (Z1-Z6) — must match Grapher.cpp
static const int menuFuncColors[6] = {
	C_BLUE,
	C_RED,
	C_GREEN,
	C_RGB(255, 165, 0),
	C_RGB(128, 0, 128),
	C_RGB(0, 128, 128)
};
#endif

void Menu::PrintTitle()
{
	uString title = "Graph Func   :";
	gRenderer->PrintTextXY(0, 0, title, 0);

#ifdef FXCG50
	uString rangeVar = "Z=";
	gRenderer->PrintTextXY(200, 0, rangeVar, 0);
#else
	uString rangeVar = "Z=";
	gRenderer->PrintTextXY(85, 0, rangeVar, 0);
#endif
}

void Menu::PrintFunctions(bool drawSelector)
{
#ifdef FXCG50
	int lineHeight = 28;   // taller rows with spacing
	int startY = 20;       // below title
	int textOffsetY = 6;   // center text vertically in row
	int eqOffsetX = 40;    // equation text X offset
	int colorIndicatorX = gRenderer->SCREEN_WIDTH - 20; // right side color block
#else
	int lineHeight = 8;
	int startY = 8;
	int textOffsetY = 0;
	int eqOffsetX = 18;
#endif

	for(int i = 0; i < 6; i++)
	{
		int rowY = startY + i * lineHeight;

		if (drawSelector == true)
		{
			if (i == this->funcSelector)
			{
				gRenderer->DrawBox(0, rowY, gRenderer->SCREEN_WIDTH - 1, rowY + lineHeight, 0);
			}
		}

		uString ID;
		ID.ForceLength(5);

		sprintf((char *)ID.GetText(), "Z%i",(i + 1));

		if(func[i].GetEquation().GetLen() == 0)
		{
			ID[2] = ':';
			ID[3] = ' ';
		}
		else
		{
			if(func[i].IsDrawable() == true)
			{
				ID[2] = '|';
				ID[3] = ' ';
			}
			else
			{
				ID[2] = '=';
				ID[3] = ' ';
			}
		}

		int textY = rowY + textOffsetY;

		if (drawSelector == true)
		{
			gRenderer->PrintTextXY(0, textY, ID, i == this->funcSelector);
			gRenderer->PrintTextXY(eqOffsetX, textY, func[i].GetEquation(), i == this->funcSelector);
		}
		else
		{
			gRenderer->PrintTextXY(0, textY, ID, 0);
			gRenderer->PrintTextXY(eqOffsetX, textY, func[i].GetEquation(), 0);
		}

#ifdef FXCG50
		// Draw color indicator block on the right
		drect(colorIndicatorX, rowY + 4, colorIndicatorX + 12, rowY + lineHeight - 4, menuFuncColors[i]);
#endif
	}
}

void Menu::PrintUI()
{
	this->selectBut.Render(gRenderer);
	this->drawBut.Render(gRenderer);
	this->VWindowBut.Render(gRenderer);
	this->DeleteBut.Render(gRenderer);
}

uString Menu::TextInput(key_event_t *ev)
{
	int funcNum = this->GetFuncNum();
	uString text = this->CurrentString();

#ifdef FXCG50
	int lineHeight = 28;
	int startY = 20;
	int eqOffsetX = 40;
#else
	int lineHeight = 8;
	int startY = 8;
	int eqOffsetX = 18;
#endif

	Point TL;
	TL.x = eqOffsetX;
	TL.y = startY + funcNum * lineHeight;

	Point BR;
	BR.x = gRenderer->SCREEN_WIDTH - 1;
	BR.y = TL.y + lineHeight;

	EditTextState EditText(this->gRenderer);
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

void Menu::DisplayNoSelector()
{
	gRenderer->ClearScreen();
	this->PrintTitle();
	this->PrintFunctions(false);
	this->PrintUI();
	gRenderer->UpdateScreen();
}

Menu::Menu(Renderer* origRenderer) : GameStatus(origRenderer, MAINMENU)
{
	this->funcSelector = 0;

#ifdef FXCG50
	int btnW = 66;
	int btnY = 224 - 14;
#else
	int btnW = 21;
	int btnY = 7 * 8;
#endif

	this->selectBut.SetPos(btnW * 0, btnY);
	this->selectBut.SetText("Sel");
	this->selectBut.SetTrigger(KEY_F1);

	this->DeleteBut.SetPos(btnW * 1, btnY);
	this->DeleteBut.SetText("Del");
	this->DeleteBut.SetTrigger(KEY_F2);

	this->drawBut.SetPos(btnW * 5, btnY);
	this->drawBut.SetText("Draw");
	this->drawBut.SetTrigger(KEY_F6);

	this->VWindowBut.SetPos(btnW * 2, btnY);
	this->VWindowBut.SetText("VWin");
	this->VWindowBut.SetTrigger(KEY_F3);
}

bool Menu::Input()
{
	key_event_t ev = getkey();

	if (selectBut.HandleEvent(&ev))
	{
		func[funcSelector].SetDrawable(!func[funcSelector].IsDrawable());
		if (!func[funcSelector].IsDrawable())
		{
			func[funcSelector].ClearGrid();
		}
	}
	else if (DeleteBut.HandleEvent(&ev))
	{
		uString clear = "";
		func[funcSelector].SetEquation(clear);
		func[funcSelector].ClearGrid();
		func[funcSelector].SetDrawable(false);
	}
	else if (VWindowBut.HandleEvent(&ev))
	{
		this->nextState = VWINDOW;
		return false;
	}
	else if (drawBut.HandleEvent(&ev))
	{
		this->nextState = GRAPHER;
		return false;
	}
	else
	{
		switch (ev.key)
		{
		case KEY_RIGHT:
		{
			this->DisplayNoSelector();
			uString text = this->TextInput(&ev);
			this->SetCurrentFunction(text);
			break;
		}
		case KEY_LEFT:
		{
			break;
		}

		case KEY_UP:
		{
			funcSelector--;
			break;
		}
		case KEY_DOWN:
		{
			funcSelector++;
			break;
		}

		case KEY_EXIT:
		{
			//do nothing
			break;
		}

		default:
		{
			//if its none of the special case keys then edit the text
			this->DisplayNoSelector();
			uString text = this->TextInput(&ev);
			this->SetCurrentFunction(text);
			break;
		}
		}
	}
	return true;
}


bool Menu::Proccess()
{
	if(funcSelector < 0)
	{
		funcSelector = 0;
	}
	else if (funcSelector > 5)
	{
		funcSelector = 5;
	}

	return true;
}


void Menu::Display()
{
	gRenderer->ClearScreen();
	this->PrintTitle();
	this->PrintFunctions();
	this->PrintUI();
	gRenderer->UpdateScreen();
}

uString& Menu::CurrentString()
{
	return this->func[funcSelector].GetEquation();
}

int Menu::GetFuncNum()
{
	return this->funcSelector;
}

bool Menu::SetCurrentFunction(const uString& text)
{
	func[funcSelector].GetEquation() = text;
	func[funcSelector].SetDrawable(true);
	return true;
}


Function* Menu::GetFunctions()
{
	return func;
}


Menu::~Menu()
{
}
