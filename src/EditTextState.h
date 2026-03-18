#ifndef EDITTEXTSTATE_H
#define EDITTEXTSTATE_H

#include "GameStatus.h"
#include "uString.h"
#include "Point.h"
#include "ButtonUI.h"
#include <gint/keyboard.h>

extern "C"
{
	#include <stdio.h>
}

enum ButState
{
	MAIN_BUT,
	FUNCTION_BUT
};

class EditTextState : public GameStatus
{
	uString text;

	Point topLeft;
	Point botRight;

	int curserPos;

	//for display purposes only
	int curserStart;

	ButState buttonState;
	//MAIN buttons
	ButtonUI xVarBut;
	ButtonUI yVarBut;
	ButtonUI FunctBut;

	//FUNCTION buttons
	ButtonUI unitStep;
	ButtonUI rampFunc;
	ButtonUI rectFunction;
	ButtonUI TriangleFunc;
	ButtonUI SignumFunc;
	ButtonUI SincFunc;

	bool EnteredText(int mKey, bool shift);
	uString textBuffer;

	//Writes to the end of the string
	bool WriteEnd(const uString& mText);

public:

	//constructor
	EditTextState(Renderer* gRenderer);

	bool LoadText(uString& input);

	bool LoadPosition(Point& TR, Point& BL);

	bool LoadTextAndPos(uString& inputText, Point& TR, Point& BL);

	bool Input();

	bool proccessAInput(key_event_t *ev);

	bool Proccess();
	void Display();

	uString& GetText();
};

#endif
