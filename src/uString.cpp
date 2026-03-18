#include "uString.h"
#include <gint/display.h>
#include <gint/keyboard.h>

extern "C"
{
	#include <stdio.h>
	#include <string.h>
}

#ifndef NULL
	#define NULL 0
#endif

void uString::ErrorPrint(const char * errorMessage)
{
	dclear(C_WHITE);

	//can fit 25 charactors per line.
	int size = uString::Lenof(errorMessage);
	int linesNo = (size - 1) / 25 + 1;
	int start = 0;
	char lineText[26];

	for(int i = 0; i < linesNo; i++)
	{
		start = i*25;
		int copyLen = 25;
		if (start + copyLen > size)
			copyLen = size - start;
		memcpy(lineText, errorMessage + start, copyLen);
		lineText[copyLen] = '\0';
		dtext(4, 8 + i * 10, C_BLACK, lineText);
	}

	dupdate();

	// wait for a key press
	getkey();
}


int uString::Lenof(const char* s)
{
	int len = 0;
	while(s[len] != '\0')
	{
		len++;
	}
	return len;
}

int uString::ConvertToInt(uString& sValue)
{
	int output = 0;
	sscanf((const char *)sValue.GetText(), "%d", &output);

	return output;
}

float uString::ConvertToFloat(uString& sValue)
{
	float output = 0.0;
	sscanf((const char *)sValue.GetText(), "%f", &output);
	return output;
}


uString::uString()
{
	this->length = 0;
	this->capacity = 0;
	text = NULL;

	this->SetText("");
}

uString::uString(const char * s, int roughSize)
{
	this->length = 0;
	this->capacity = 0;
	text = NULL;

	this->SetText(s, roughSize);
}

uString::uString(const uString& str)
{
	this->length = 0;
	this->capacity = 0;
	text = NULL;

	this->operator=(str);

	if (!text)
	{
		uString::ErrorPrint("unable to copy the string with a copy constructor");
		this->SetText("");
	}
}

bool uString::SetText(const char * inputText, int roughSize)
{
	//first clear the array
	if(text != NULL)
	{
		this->Clear();
	}
	int sizeTemp = uString::Lenof(inputText);
	int capTemp = sizeTemp + 1; //add one for the '\0'

	if (roughSize != 0)
	{
		if (capTemp > roughSize + 10)
		{
			uString::ErrorPrint("Looping too many times\n");
		}
	}
	this->text = new unsigned char[capTemp];
	if(!this->text)
	{
		uString::ErrorPrint("Ran out of space to create a string");
		return false;
	}

	for (int i = 0; i < sizeTemp; i++)
	{
		this->text[i] = (unsigned char) inputText[i];
	}

	this->text[sizeTemp] = '\0';

	this->length = sizeTemp;
	this->capacity = capTemp;
	return true;
}


void uString::operator=(const uString& str)
{
	if (str.GetLen() >= 0)
	{
		int lengthTemp = str.GetLen();
		int capTemp = lengthTemp + 1;

		ForceLength(capTemp);

		this->length = lengthTemp;
		this->capacity = capTemp;

		memcpy(this->text, str.GetText(), length);
	}
}
void uString::operator=(const char* s)
{
	this->SetText(s);
}

unsigned char& uString::operator[](const int& index)
{
	if (index < 0 || index >= capacity)
	{
		uString::ErrorPrint("element not in string boundaries");
		return text[0];
	}
	return this->text[index];
}

void uString::Clear()
{
	if(this->text != NULL)
	{
		delete[] this->text;
		this->text = NULL;
	}
	this->length = 0;
	this->capacity = 0;
}

bool uString::erase(int ele, int number)
{
	if (ele + number > this->GetLen())
	{
		uString::ErrorPrint("element to erase not in the string's length");
		return false;
	}

	for (int i = ele; i < this->GetLen(); i++)
	{
		if (i + number < this->GetLen())
		{
			text[i] = text[i + number];
		}
		else
		{
			text[i] = ' ';
		}
	}

	this->length = this->length - number;

	return true;
}

bool uString::Insert(int ele, uString& mText)
{
	if (ele < 0 || ele >= capacity)
	{
		uString::ErrorPrint("inserting outside the boundaries of the text");
		return false;
	}

	int size = mText.GetLen();

	if (this->length + size >= this->capacity)
	{
		int newCapacity = capacity;
		while (this->length + size >= newCapacity)
		{
			newCapacity = 2 * newCapacity;
		}

		unsigned char * textTemp = new unsigned char[newCapacity];

		if (!textTemp)
		{
			uString::ErrorPrint("ran out of space to copy the string to");
			return false;
		}

		for (int i = 0; i < this->length; i++)
		{
			textTemp[i] = this->text[i];
		}

		for (int i = length; i < newCapacity - 1; i++)
		{
			textTemp[i] = ' ';
		}

		textTemp[newCapacity - 1] = '\0';

		delete[] this->text;

		this->text = textTemp;

		this->capacity = newCapacity;
	}

	for (int i = length - 1; i >= ele; i--)
	{
		if (!this->text[i + size])
		{
			uString::ErrorPrint("holy shit nearly deleted the \\0");
			return false;
		}
		this->text[i + size] = this->text[i];
	}

	for (int i = 0; i < size; i++)
	{
		this->text[i + ele] = mText[i];
	}

	this->length += size;

	return true;
}

bool uString::pop_back()
{
	return this->erase(this->length - 1, 1);
}

uString uString::Split(int start, int end)
{
	if (start < 0 || start >= capacity)
	{
		uString::ErrorPrint("start position is not inside the uString");
		return " ";
	}
	else if (end <= 0 || end > capacity)
	{
		uString::ErrorPrint("end position is not inside the uString");
		return " ";
	}
	else if (start >= end)
	{
		uString::ErrorPrint("start position is greater or equal than end position");
		return " ";
	}

	int outLen = end - start + 1;

	uString outputString;
	outputString.ForceLength(outLen);

	int count = 0;

	for (int i = start; i < end; i++)
	{
		if (count >= outLen)
		{
			uString::ErrorPrint("split in string class looping too many times");
		}
		outputString[count] = this->operator[](i);
		count++;
	}

	return outputString;
}

const unsigned char* uString::GetText() const
{
	return text;
}


bool uString::ForceLength(const int& size)
{
	if (size <= 0)
	{
		return false;
	}
	if (this->text != NULL)
	{
		this->Clear();
	}

	text = new unsigned char[size];

	if (!text)
	{
		uString::ErrorPrint("Can't change size of string");
		return false;
	}

	length = size - 1;
	capacity = size;

	memset(text, ' ', length);

	text[capacity - 1] = '\0';

	return true;
}

int uString::GetLen() const
{
	return this->length;
}

int uString::GetCapacity() const
{
	return this->capacity;
}

uString::~uString()
{
	this->Clear();
}
