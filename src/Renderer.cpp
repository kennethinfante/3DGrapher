#include "Renderer.h"
#include "clip.h"

Renderer::Renderer(const int& width, const int& height)
	:SCREEN_WIDTH(width), SCREEN_HEIGHT(height)
{
	//assuming calculator is using the default font
	fontWidth = 6;
	fontHeight = 8;
}

void Renderer::DrawLine(int x1, int y1, int x2, int y2, bool inBlack) const
{
	if (!clip_line(x1, y1, x2, y2, SCREEN_WIDTH, SCREEN_HEIGHT))
		return;

	dline(x1, y1, x2, y2, inBlack ? C_BLACK : C_WHITE);
}

void Renderer::DrawLineColor(int x1, int y1, int x2, int y2, int color) const
{
	if (!clip_line(x1, y1, x2, y2, SCREEN_WIDTH, SCREEN_HEIGHT))
		return;

	dline(x1, y1, x2, y2, color);
}


void Renderer::PrintTextMini(const int& x, const int& y, const uString& s, const int& drawType) const
{
	if (x < 0 || x >= this->SCREEN_WIDTH)
	{
		return;
	}
	else if (y < 0 || y >= this->SCREEN_HEIGHT)
	{
		return;
	}

	if(s.GetLen() <= 0)
	{
		return;
	}
	// gint: use dtext with small font
	// drawType 0 = black on transparent (overwrite)
	dtext(x, y, C_BLACK, (const char *)s.GetText());
}

void Renderer::PrintTextMini(const int& x, const int& y, const char* s, const int& drawType) const
{
	if (x < 0 || x >= this->SCREEN_WIDTH) return;
	if (y < 0 || y >= this->SCREEN_HEIGHT) return;
	if (!s || !s[0]) return;
	dtext(x, y, C_BLACK, s);
}

void Renderer::PrintTextXY(const int& x, const int& y, const uString& s, const int& drawType) const
{
	if (x < 0 || x >= this->SCREEN_WIDTH)
	{
		return;
	}
	else if (y < 0 || y >= this->SCREEN_HEIGHT)
	{
		return;
	}
	if (s.GetLen() <= 0)
	{
		return;
	}

	if (drawType == 0)
	{
		// black text on transparent background
		dtext(x, y, C_BLACK, (const char *)s.GetText());
	}
	else
	{
		// white text on transparent background
		dtext(x, y, C_WHITE, (const char *)s.GetText());
	}
}

void Renderer::PrintTextXY(const int& x, const int& y, const char* s, const int& drawType) const
{
	if (x < 0 || x >= this->SCREEN_WIDTH) return;
	if (y < 0 || y >= this->SCREEN_HEIGHT) return;
	if (!s || !s[0]) return;
	dtext(x, y, drawType == 0 ? C_BLACK : C_WHITE, s);
}

void Renderer::DrawBox(const int& x1, const int& y1, const int& x2, const int& y2, bool inverted) const
{
	if (inverted == false)
	{
		drect(x1, y1, x2 - 1, y2 - 1, C_BLACK);
	}
	else
	{
		drect(x1, y1, x2 - 1, y2 - 1, C_WHITE);
	}
}

void Renderer::ClearScreen() const
{
	dclear(C_WHITE);
}

void Renderer::ClearScreen(Point topLeft, Point botRight) const
{
	drect(topLeft.x, topLeft.y, botRight.x - 1, botRight.y - 1, C_WHITE);
}

void Renderer::UpdateScreen() const
{
	dupdate();
}

Renderer::~Renderer()
{
}
