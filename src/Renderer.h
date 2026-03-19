#ifndef RENDERER_H
#define RENDERER_H

#ifndef NULL
	#define NULL 0
#endif

#include <gint/display.h>

#include "Mesh.h"
#include "Point.h"
#include "uString.h"

class Renderer
{
	friend class Triangle;
public:

	const int SCREEN_WIDTH;
	const int SCREEN_HEIGHT;

	//so curser knows how many pixels to jump
	int fontWidth;

	//so curser knows how heigh it should be
	int fontHeight;

	//constructor
	Renderer(const int& width, const int& height);

	void DrawLine(int x1, int y1, int x2, int y2, bool inBlack = true) const;
	void DrawLineColor(int x1, int y1, int x2, int y2, int color) const;

	//drawType = 0 (overwrite)
	void PrintTextMini(const int& x, const int& y, const uString& s, const int& drawType) const;
	void PrintTextMini(const int& x, const int& y, const char* s, const int& drawType) const;

	//drawType = 0 (black text)
	//drawType = 1 (white text)
	void PrintTextXY(const int& x, const int& y, const uString& s, const int& drawType) const;
	void PrintTextXY(const int& x, const int& y, const char* s, const int& drawType) const;

	void DrawBox(const int& x1, const int& y1, const int& x2, const int& y2, bool inverted) const;

	void ClearScreen() const;

	//overload method ClearScreen()
	void ClearScreen(Point topLeft, Point botRight) const;

	void UpdateScreen() const;

	~Renderer();
};

#endif //RENDERER_H
