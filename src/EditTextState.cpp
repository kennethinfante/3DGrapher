#include "EditTextState.h"

bool EditTextState::EnteredText(int mKey, bool shift)
{
	bool validText = true;

	if (mKey == KEY_0) { textBuffer = "0"; }
	else if (mKey == KEY_1) { textBuffer = "1"; }
	else if (mKey == KEY_2) { textBuffer = "2"; }
	else if (mKey == KEY_3) { textBuffer = "3"; }
	else if (mKey == KEY_4) { textBuffer = "4"; }
	else if (mKey == KEY_5) { textBuffer = "5"; }
	else if (mKey == KEY_6) { textBuffer = "6"; }
	else if (mKey == KEY_7) { textBuffer = "7"; }
	else if (mKey == KEY_8) { textBuffer = "8"; }
	else if (mKey == KEY_9) { textBuffer = "9"; }
	else if (mKey == KEY_DOT) { textBuffer = "."; }
	else if (mKey == KEY_NEG) { textBuffer = "-"; }
	else if (mKey == KEY_ADD) { textBuffer = "+"; }
	else if (mKey == KEY_SUB) { textBuffer = "-"; }
	else if (mKey == KEY_MUL) { textBuffer = "*"; }
	else if (mKey == KEY_DIV) { textBuffer = "/"; }
	else if (mKey == KEY_LEFTP) { textBuffer = "("; }
	else if (mKey == KEY_RIGHTP) { textBuffer = ")"; }
	else if (mKey == KEY_XOT) { textBuffer = "X"; }
	else if (mKey == KEY_LN) { textBuffer = shift ? "Exp(" : "Ln("; }
	else if (mKey == KEY_LOG) { textBuffer = shift ? "10^" : "Log("; }
	else if (mKey == KEY_SIN) { textBuffer = shift ? "Asin(" : "Sin("; }
	else if (mKey == KEY_COS) { textBuffer = shift ? "Acos(" : "Cos("; }
	else if (mKey == KEY_TAN) { textBuffer = shift ? "Atan(" : "Tan("; }
	else if (mKey == KEY_POWER) { textBuffer = "^"; }
	else if (mKey == KEY_SQUARE) { textBuffer = shift ? "Sqrt(" : "^2"; }
	else if (mKey == KEY_EXP) { textBuffer = shift ? "Pi" : "*10^"; }
	else
	{
		validText = false;
	}
	return validText;
}

bool EditTextState::WriteEnd(const uString& mText)
{
	uString temp = mText;
	this->text.Insert(curserPos, temp);
	curserPos += temp.GetLen();
	return true;
}

EditTextState::EditTextState(Renderer* gRenderer) : GameStatus(gRenderer, EDITTEXT)
{
	curserPos = 0;
	curserStart = curserPos;
	buttonState = MAIN_BUT;

#ifdef FXCG50
	int btnW = 66;
	int btnY = 224 - 14;
#else
	int btnW = 21;
	int btnY = 7 * 8;
#endif

	this->xVarBut.SetPos(btnW * 0, btnY);
	this->xVarBut.SetText("X");
	this->xVarBut.SetTrigger(KEY_F1);

	this->yVarBut.SetPos(btnW * 1, btnY);
	this->yVarBut.SetText("Y");
	this->yVarBut.SetTrigger(KEY_F2);

	this->FunctBut.SetPos(btnW * 3, btnY);
	this->FunctBut.SetText("FUNC");
	this->FunctBut.SetTrigger(KEY_F4);

	this->unitStep.SetPos(btnW * 0, btnY);
	this->unitStep.SetText("USTP");
	this->unitStep.SetTrigger(KEY_F1);

	this->rampFunc.SetPos(btnW * 1, btnY);
	this->rampFunc.SetText("RAMP");
	this->rampFunc.SetTrigger(KEY_F2);

	this->rectFunction.SetPos(btnW * 2, btnY);
	this->rectFunction.SetText("RECT");
	this->rectFunction.SetTrigger(KEY_F3);

	this->TriangleFunc.SetPos(btnW * 3, btnY);
	this->TriangleFunc.SetText("TRI");
	this->TriangleFunc.SetTrigger(KEY_F4);

	this->SignumFunc.SetPos(btnW * 4, btnY);
	this->SignumFunc.SetText("SGN");
	this->SignumFunc.SetTrigger(KEY_F5);

	this->SincFunc.SetPos(btnW * 5, btnY);
	this->SincFunc.SetText("SINC");
	this->SincFunc.SetTrigger(KEY_F6);
}


bool EditTextState::LoadText(uString& input)
{
	if(this->text.GetLen() != 0)
	{
		this->text = "";
	}
	this->text = input;

	return true;
}

bool EditTextState::LoadPosition(Point& TR, Point& BL)
{
	this->topLeft.x = TR.x;
	this->topLeft.y = TR.y;

	this->botRight.x = BL.x;
	this->botRight.y = BL.y;

	curserPos = 0;
	return true;
}

bool EditTextState::LoadTextAndPos(uString& inputText, Point& TR, Point& BL)
{
	this->LoadText(inputText);
	this->LoadPosition(TR, BL);
	return true;
}

bool EditTextState::Input()
{
	key_event_t ev = getkey();

	if (proccessAInput(&ev) == false)
	{
		return false;
	}

	return true;
}

bool EditTextState::proccessAInput(key_event_t *ev)
{
	if (buttonState == MAIN_BUT)
	{
		if (xVarBut.HandleEvent(ev))
		{
			WriteEnd("X");
		}
		else if (yVarBut.HandleEvent(ev))
		{
			WriteEnd("Y");
		}
		else if (FunctBut.HandleEvent(ev))
		{
			buttonState = FUNCTION_BUT;
		}
	}
	else if (buttonState == FUNCTION_BUT)
	{
		if (unitStep.HandleEvent(ev))
		{
			WriteEnd("u(");
		}
		else if (rampFunc.HandleEvent(ev))
		{
			WriteEnd("r(");
		}
		else if (rectFunction.HandleEvent(ev))
		{
			WriteEnd("rect(");
		}
		else if (TriangleFunc.HandleEvent(ev))
		{
			WriteEnd("tri(");
		}
		else if (SignumFunc.HandleEvent(ev))
		{
			WriteEnd("sgn(");
		}
		else if (SincFunc.HandleEvent(ev))
		{
			WriteEnd("sinc(");
		}
	}

	switch (ev->key)
	{
	case KEY_RIGHT:
		if (curserPos < text.GetLen())
		{
			curserPos++;
		}
		break;

	case KEY_LEFT:
		if (curserPos > 0)
		{
			curserPos--;
		}
		break;

	case KEY_DEL:
	{
		if (curserPos > 0)
		{
			if (text.GetLen() == curserPos)
			{
				text.pop_back();
				curserPos--;
			}
			else
			{
				text.erase(curserPos - 1, 1);
				curserPos--;
			}
		}
		break;
	}
	case KEY_ACON:
	{
		text = "";
		curserPos = 0;
		break;
	}

	case KEY_EXE:
	{
		this->nextState = MAINMENU;
		return false;
	}
	case KEY_EXIT:
	{
		//exit out of submenus before exitting editor
		if (buttonState != MAIN_BUT)
		{
			buttonState = MAIN_BUT;
		}
		else
		{
			this->nextState = MAINMENU;
			return false;
		}
		break;
	}

	default:
		break;
	}

	//textInput
	if (EnteredText(ev->key, ev->shift))
	{
		WriteEnd(textBuffer);
	}
	return true;
}

bool EditTextState::Proccess()
{
	return true;
}

void EditTextState::Display()
{
	//clear where text go
	gRenderer->ClearScreen(topLeft, botRight);

	//clear where buttons go
	Point ButTop;
	ButTop.x = 0;
#ifdef FXCG50
	ButTop.y = 224 - 14;
#else
	ButTop.y = 7 * 8;
#endif

	Point ButBot;
	ButBot.x = gRenderer->SCREEN_WIDTH - 1;
	ButBot.y = gRenderer->SCREEN_HEIGHT - 1;
	gRenderer->ClearScreen(ButTop, ButBot);

#ifdef FXCG50
	int maxLength = 60;
#else
	int maxLength = 18;
#endif

	if (curserPos > curserStart + maxLength)
	{
		int steps = curserPos - (curserStart + maxLength);
		curserStart = curserStart + steps;
	}
	else if (curserPos <= curserStart)
	{
		int steps = 0;
		if (curserStart > maxLength)
		{
			steps = -maxLength;
		}
		else
		{
			steps = -curserStart;
		}
		curserStart = curserStart + steps;
	}

	int curserDisplayPos = curserPos - curserStart;

	uString displayedText;
	displayedText.ForceLength(19);

	if (text.GetLen() > 0)
	{
		displayedText = text.Split(curserStart, text.GetLen());
	}
	else
	{
		displayedText = text;
	}

	gRenderer->PrintTextXY(topLeft.x, topLeft.y, displayedText, 0);

#ifdef FXCG50
	// CG50 uses a proportional font — measure actual text width for cursor
	int curserX;
	if (curserDisplayPos > 0 && displayedText.GetLen() > 0)
	{
		// Get the substring up to the cursor position
		uString beforeCursor = displayedText.Split(0, curserDisplayPos);
		int tw, th;
		dsize((const char *)beforeCursor.GetText(), NULL, &tw, &th);
		curserX = topLeft.x + tw;
	}
	else
	{
		curserX = topLeft.x;
	}
#else
	int curserX = topLeft.x + curserDisplayPos * gRenderer->fontWidth;
#endif
	gRenderer->DrawBox(curserX, topLeft.y, curserX + 1, botRight.y, 0);

	if (buttonState == MAIN_BUT)
	{
		this->xVarBut.Render(gRenderer);
		this->yVarBut.Render(gRenderer);
		this->FunctBut.Render(gRenderer);
	}
	else if (buttonState == FUNCTION_BUT)
	{
		this->unitStep.Render(gRenderer);
		this->rampFunc.Render(gRenderer);
		this->rectFunction.Render(gRenderer);
		this->TriangleFunc.Render(gRenderer);
		this->SignumFunc.Render(gRenderer);
		this->SincFunc.Render(gRenderer);
	}

	gRenderer->UpdateScreen();
}



uString& EditTextState::GetText()
{
	return text;
}
