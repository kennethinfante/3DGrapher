#include "Mesh.h"

#ifndef NULL
	#define NULL 0
#endif

Mesh::Mesh() : Object()
{
	this->vertices = NULL;
	this->indicesArray = NULL;
	this->pixels = NULL;
	vertexCount = 0;
	indicesCount = 0;
}

bool Mesh::SetSpace(const int& vertexSize, const int& indicesSize)
{
	this->VertexResize(vertexSize);
	this->PixelsResize();
	this->IndicesArrayResize(indicesSize);
	return true;
}

void Mesh::ClearSpace()
{
	if (this->vertices)
	{
		delete[] this->vertices;
		this->vertices = NULL;
	}

	if (this->pixels)
	{
		delete[] this->pixels;
		this->pixels = NULL;
	}

	if (this->indicesArray)
	{
		delete[] this->indicesArray;
		this->indicesArray = NULL;
	}
}

bool Mesh::VertexResize(const int& n)
{
	if (vertices != NULL)
	{
		delete[] this->vertices;
		this->vertices = NULL;
	}

	vertices = new Vec4[n];

	if (!vertices)
	{
		return false;
	}

	this->vertexCount = n;
	return true;
}

bool Mesh::PixelsResize()
{
	if (pixels != NULL)
	{
		delete[] this->pixels;
		this->pixels = NULL;
	}

	pixels = new Vec4[this->vertexCount];

	if (!pixels)
	{
		return false;
	}

	return true;
}


bool Mesh::IndicesArrayResize(const int& n)
{
	if (indicesArray != NULL)
	{
		delete[] this->indicesArray;
		this->indicesArray = NULL;
	}

	indicesArray = new int[n];

	if (!indicesArray)
	{
		return false;
	}

	this->indicesCount = n;
	return true;
}

int Mesh::GetIndicesCount()
{
	return this->indicesCount;
}

int Mesh::GetFaceCount()
{
	return indicesCount / 3;
}

int Mesh::GetPixelstCount()
{
	return vertexCount;
}

int Mesh::GetVertexCount()
{
	return vertexCount;
}


Vec4& Mesh::GetVertex(const int& i)
{
	return this->vertices[i];
}

Vec4& Mesh::GetPixel(const int& i)
{
	return this->pixels[i];
}


int& Mesh::GetIndice(const int& i)
{
	return this->indicesArray[i];
}



Mesh::~Mesh()
{
	delete[] this->vertices;
	this->vertices = NULL;

	delete[] this->pixels;
	this->pixels = NULL;

	delete[] this->indicesArray;
	this->indicesArray = NULL;
}
