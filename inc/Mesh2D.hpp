#ifndef H_Mesh2D
#define H_Mesh2D
#include "Types.hpp"
#include "ComponentBase.hpp"
#include "Transformation.hpp"
#include <iostream>
#include <string.h>


class Mesh2D: public ComponentBase
{
	Vector2f * Vertecies;
	int VerteciesCount;

	int * Triangles;
	int TrianglesCount;

public:
	Mesh2D();
	Mesh2D(float startX, float stopX, float startY, float stopY);
	~Mesh2D();

	void Render2D(Transformation & transform);

	void Print();

	ComponentType ComponentTypeID()
	{
		return MESH2D;
	}
};

#endif
