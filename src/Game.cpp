#include "Game.h"


Game::Game(const int& widthRes, const int& heightRes) : gRenderer(widthRes, heightRes), ViewWindow(&gRenderer), Engine3D(&gRenderer, &ViewWindow), MainMenu(&gRenderer), EditText(&gRenderer)
{
	currentState = &MainMenu;
}


bool Game::UpdateCurrentState()
{
	StateType from = currentState->state;
	StateType destiny = currentState->nextState;

	if (from == MAINMENU && destiny == GRAPHER)
	{
		Engine3D.LoadFunctions(MainMenu.GetFunctions());
		currentState = &Engine3D;
	}
	else if (from == MAINMENU && destiny == VWINDOW)
	{
		currentState = &ViewWindow;
	}
	else if (from == GRAPHER && destiny == MAINMENU)
	{
		currentState = &MainMenu;
	}
	else if (from == VWINDOW && destiny == MAINMENU)
	{
		currentState = &MainMenu;
	}
	else
	{
		//do nothing
	}

	return true;
}



bool Game::RunCurrentState()
{
	currentState->Proccess();

	currentState->Display();

	bool mContinue = currentState->Input();

	return mContinue;
}
