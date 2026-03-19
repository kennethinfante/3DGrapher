#include <gint/gint.h>
#include <gint/display.h>
#include <gint/keyboard.h>

#include "Game.h"

int main(void)
{
	//change resolution of application here
	//heap-allocated to avoid stack overflow on the calculator
#ifdef FXCG50
	Game *application = new Game(396, 224);
#else
	Game *application = new Game(128, 64);
#endif

	bool quit = false;
	while (!quit)
	{

		application->UpdateCurrentState();

		bool mContinue = true;
		while (mContinue == true)
		{
			mContinue = application->RunCurrentState();
		}


		if (application->currentState->nextState == QUIT)
		{
			quit = true;
		}

	}

	delete application;
	return 0;
}
