#ifndef MESH_H
#define MESH_H

#include "Object.h"

class Mesh : public Object
{

	Vec4 * vertices;
	Vec4 * pixels;
	int * indicesArray;
	int vertexCount;
	int indicesCount;

public:

	Mesh();

	bool SetSpace(const int& vertexSize, const int& indicesSize);
	void ClearSpace();

	bool VertexResize(const int& n);
	bool PixelsResize();
	bool IndicesArrayResize(const int& n);

	int GetIndicesCount();
	int GetFaceCount();
	int GetPixelstCount();
	int GetVertexCount();

	Vec4& GetVertex(const int& i);
	Vec4& GetPixel(const int& i);
	int& GetIndice(const int& i);

	~Mesh();

};

#endif
