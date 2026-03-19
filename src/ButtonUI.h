#ifndef BUTTONUI_H
#define BUTTONUI_H

#ifdef FXCG50
#define BUTTON_WIDTH 64
#define BUTTON_HEIGHT 14
#else
#define BUTTON_WIDTH 20
#define BUTTON_HEIGHT 7
#endif

#include "Point.h"
#include "uString.h"
#include "Renderer.h"
#include <gint/keyboard.h>

class ButtonUI
{
	//stores the topleft corner of the button
	Point mPosition;

	int width;
	int height;

	uString title;

	int trigger; // gint key code

public:
	//constructor
	ButtonUI();

	bool SetPos(int x, int y, int mWidth = -1, int mHeight = -1);
	bool SetText(const uString& mTitle);

	bool SetTrigger(int mTrigger);
	bool HandleEvent(key_event_t *ev);

	void Render(Renderer * gRenderer, int mX = -1, int mY = -1);

};

#endif
