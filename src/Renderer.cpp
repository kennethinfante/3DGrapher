#include "Renderer.h"

Renderer::Renderer(const int& width, const int& height)
	:SCREEN_WIDTH(width), SCREEN_HEIGHT(height)
{
	//assuming calculator is using the default font
	fontWidth = 6;
	fontHeight = 8;
}

void Renderer::DrawLine(int x1, int y1, int x2, int y2, bool inBlack) const
{

	if ((y1 < 0 && y2 < 0) || (y1 > SCREEN_HEIGHT&&y2 > SCREEN_HEIGHT) || (x1 < 0 && x2 < 0) || (x2 > SCREEN_WIDTH&&x1 > SCREEN_WIDTH))
	{
		return;
	}
	if (x1 >= SCREEN_WIDTH)
	{
		if (x1 - x2 == 0)
		{
			return;
		}
		else
		{
			y1 = y2 + (SCREEN_WIDTH - x2) * (y1 - y2) / (x1 - x2);
		}
		x1 = SCREEN_WIDTH;
	}
	if (x1 < 0)
	{
		y1 = y2 - (x2 - 0) * (y1 - y2) / (x1 - x2);
		x1 = 0;
	}
	if (y1 >= SCREEN_HEIGHT)
	{
		if (y1 - y2 == 0)
		{
			return;
		}
		else
		{
			x1 = x2 + (SCREEN_HEIGHT - y2) * (x1 - x2) / (y1 - y2);
			y1 = SCREEN_HEIGHT;
		}
	}
	if (y1 < 0)
	{
		if (y1 - y2 == 0)
		{
			return;
		}
		else
		{
			x1 = x2 - (y2 - 0) * (x1 - x2) / (y1 - y2);
			y1 = 0;
		}
	}

	if (x2 >= SCREEN_WIDTH)
	{
		if (x1 - x2 == 0)
		{
			return;
		}
		else
		{
			y2 = y1 + (SCREEN_WIDTH - x1) * (y1 - y2) / (x1 - x2);
			x2 = SCREEN_WIDTH;
		}
	}

	if (x2 < 0)
	{
		if (x1 - x2 == 0)
		{
			return;
		}
		else
		{
			y2 = y1 - (x1 - 0) * (y1 - y2) / (x1 - x2);
			x2 = 0;
		}
	}
	if (y2 >= SCREEN_HEIGHT)
	{
		if (y1 - y2 == 0)
		{
			return;
		}
		else
		{
			x2 = x1 + (SCREEN_HEIGHT - y1) * (x1 - x2) / (y1 - y2);
			y2 = SCREEN_HEIGHT;
		}
	}
	if (y2 < 0)
	{
		if (y1 - y2 == 0)
		{
			return;
		}
		else
		{
			x2 = x1 - (y1 - 0) * (x1 - x2) / (y1 - y2);
			y2 = 0;
		}
	}

	if(inBlack)
	{
		dline(x1, y1, x2, y2, C_BLACK);
	}
	else
	{
		dline(x1, y1, x2, y2, C_WHITE);
	}
	return;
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
