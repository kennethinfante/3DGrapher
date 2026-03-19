#ifndef GRAPHEROVERLAY_H
#define GRAPHEROVERLAY_H

#include "Renderer.h"
#include "ButtonUI.h"
#include "Function.h"
#include "uString.h"
#include "Evaluate.h"
#include "View.h"
#include "Point.h"
#include "VWindow.h"
#include <gint/keyboard.h>

#ifndef NULL
	#define NULL 0
#endif

enum UIModes
{
	NONE,
	TRACER
};

class GrapherOverlay
{
	Renderer * gRenderer;
	View * cam;
	VWindow* ViewWindow;

	UIModes UIMode;

	ButtonUI TraceBtn;
	Vec4 TraceLoc;
	Point PixelsLoc;

	ButtonUI AutoZoom;
	ButtonUI EscBtn;

	Function *func;

	void DrawCoor();
	void DrawCurser(int x, int y);

	void DrawAxes();

	void reset();
public:
	GrapherOverlay(Renderer* gRenderer, View * mCam, VWindow * origViewWindow);

	bool InputFromGrapherOverlay();

	bool Input(key_event_t *ev, Function * functions[]);

	bool Proccess();

	void Display();

	bool IsTraceActive() const { return UIMode == TRACER; }
};

#endif
