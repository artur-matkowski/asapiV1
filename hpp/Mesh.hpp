#include "Types.hpp"
#include <iostream>


class Mesh
{
	Vector3f* Vertecies;
	int VerteciesCount;

	Vector3f* Normals;
	int NormalsCount;

	int * Triangles;
	int TrianglesCount;


public:
	Mesh();

	void Render();

	void Print();
};