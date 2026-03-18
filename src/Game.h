#ifndef GAME_H
#define GAME_H

#include "Renderer.h"
#include "Grapher.h"
#include "Menu.h"
#include "EditTextState.h"
#include "VWindow.h"

class Game
{
	Renderer gRenderer;
	VWindow ViewWindow;
	Grapher Engine3D;
	Menu MainMenu;
	EditTextState EditText;

public:
	GameStatus * currentState;

	Game(const int& widthRes, const int& heightRes);

	bool UpdateCurrentState();

	bool RunCurrentState();
};

#endif
