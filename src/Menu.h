#ifndef MENU_H
#define MENU_H

#include "GameStatus.h"
#include "Function.h"
#include "uString.h"
#include "Triangle.h"
#include "Point.h"
#include "ButtonUI.h"
#include "EditTextState.h"
#include <gint/keyboard.h>

extern "C"
{
	#include <stdio.h>
}

class Menu : public GameStatus
{
	Function func[6];
	int funcSelector;

	ButtonUI selectBut;
	ButtonUI DeleteBut;
	ButtonUI drawBut;
	ButtonUI VWindowBut;

	void PrintTitle();
	void PrintFunctions(bool drawSelector = true);
	void PrintUI();

	uString TextInput(key_event_t *ev);

	void DisplayNoSelector();

public:
	Menu(Renderer* origRenderer);
	bool Input();
	bool Proccess();
	void Display();

	uString& CurrentString();
	int GetFuncNum();
	bool SetCurrentFunction(const uString& text);

	Function* GetFunctions();
	~Menu();

};

#endif
