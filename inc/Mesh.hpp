#ifndef _H_MESH
#define _H_MESH

#include "Types.hpp"
#include "ComponentBase.hpp"
#include "Transformation.hpp"
#include <iostream>
#include <string.h>

class MeshFactory;

class Mesh : public ComponentBase
{
	Vector3f * Vertecies;
	int VerteciesCount;

	Vector3f * Normals;
	int NormalsCount;

	int * Triangles;
	int TrianglesCount;

	friend MeshFactory;

public:
	Mesh();
	~Mesh();

	void Render(Transformation & transform);

	void Print();

	ComponentType ComponentTypeID()
	{
		return MESH;
	}
};


#endif