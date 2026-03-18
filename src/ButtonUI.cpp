#include "ButtonUI.h"


ButtonUI::ButtonUI()
{
	this->width = BUTTON_WIDTH;
	this->height = BUTTON_HEIGHT;
	this->mPosition.x = 0;
	this->mPosition.y = 0;
	this->trigger = 0;
}

bool ButtonUI::SetPos(int x, int y, int mWidth, int mHeight)
{
	if (x < 0 || y < 0)
	{
		uString::ErrorPrint("Position of text is invalid");
		return false;
	}

	this->mPosition.x = x;
	this->mPosition.y = y;

	if (mWidth < 0 || mHeight < 0)
	{
		return true;
	}

	mWidth = this->width;
	mHeight = this->height;

	return true;
}

bool ButtonUI::SetText(const uString& mTitle)
{
	this->title = mTitle;
	return true;
}

bool ButtonUI::SetTrigger(int mTrigger)
{
	this->trigger = mTrigger;
	return true;
}

bool ButtonUI::HandleEvent(key_event_t *ev)
{
	if(ev->key == trigger)
	{
		return true;
	}
	return false;
}


void ButtonUI::Render(Renderer *gRenderer, int mX, int mY)
{
	if (mX >= 0 && mY >= 0)
	{
		this->mPosition.x = mX;
		this->mPosition.y = mY;
	}

	int leftX = this->mPosition.x;
	int topY = this->mPosition.y;

	int rightX = leftX + this->width;
	int botY = topY + this->height;

	//draw a box
	gRenderer->DrawBox(leftX, topY, rightX, botY, 0);
	gRenderer->DrawBox(leftX + 1, topY + 1, rightX, botY, 1);

	//draw the text
	int spacerX = 3;
	int spacerY = 2;
	gRenderer->PrintTextMini(leftX + spacerX, topY + spacerY, this->title, 0);
}
