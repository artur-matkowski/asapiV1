#ifndef H_Mesh2D
#define H_Mesh2D
#include "Types.hpp"
#include "ComponentBase.hpp"
#include "Transformation.hpp"
#include <iostream>
#include <string.h>


class Mesh2D: public ComponentBase
{
public:
	Vector2f * Vertecies;
	int VerteciesCount;

	int * Triangles;
	int TrianglesCount;

	Mesh2D();
	Mesh2D(float stopX, float stopY);
	~Mesh2D();

	void Print();

	ComponentType ComponentTypeID()
	{
		return MESH2D;
	}
};

#endif
