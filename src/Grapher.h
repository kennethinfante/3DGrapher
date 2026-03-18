#ifndef GRAPHER_H
#define GRAPHER_H

#include "View.h"
#include "Function.h"
#include "GameStatus.h"
#include "Point.h"
#include "Triangle.h"
#include "Mesh.h"
#include "VWindow.h"
#include "GrapherOverlay.h"
#include <gint/keyboard.h>

extern "C"
{
	#include <math.h>
}

class Grapher : public GameStatus
{
	View cam;

	GrapherOverlay UIOverlay;

	Function* func[6];

	VWindow* ViewWindow;

	bool projectionDirty;
	bool firstLoad;

	bool AutoZoom();

public:

	Grapher(Renderer* origRenderer, VWindow * origViewWindow);

	bool LoadFunctions(Function equation[6]);

	bool Reset();

	bool Input();
	bool Proccess();
	void Display();

	~Grapher();
};

#endif
