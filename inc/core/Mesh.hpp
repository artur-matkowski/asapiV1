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
public:
	Vector3f * Vertecies = 0;
	int VerteciesCount = 0;

	Vector3f * Normals = 0;
	int NormalsCount = 0;

	Vector2f * UVs = 0;
	int UVsCount = 0;  //=VerteciesCount

	int * TriangleNormals = 0;
	int TriangleNormalsCount = 0;
	int * Triangles = 0;
	int TrianglesCount = 0;


	friend MeshFactory;

	Mesh();
	Mesh(const Mesh& m);
	~Mesh();

	void Print();

	ComponentType ComponentTypeID()
	{
		return MESH;
	}

	Mesh& operator=(const Mesh& other);
};


#endif