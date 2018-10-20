#ifndef _H_MESHBUILDER
#define _H_MESHBUILDER
#include "Mesh.hpp"
#include <string.h>


class MeshBuilder
{
public:
	Vector3f ** Vertecies;
	int* VerteciesCount;

	Vector3f ** Normals;
	int* NormalsCount;

	int ** Triangles;
	int* TrianglesCount;

 	virtual bool Build() = 0;
};


class MeshFactory
{
public:
	static bool Build(Mesh * mesh, MeshBuilder & builder)
	{
		builder.Vertecies = &(mesh->Vertecies);
		builder.VerteciesCount = &(mesh->VerteciesCount);

		builder.Normals = &(mesh->Normals);
		builder.NormalsCount = &(mesh->NormalsCount);

		builder.Triangles = &(mesh->Triangles);
		builder.TrianglesCount = &(mesh->TrianglesCount);

		return builder.Build();
	}
};


class BoxBuilder : public MeshBuilder
{
public:
	bool Build();
};


class SphereBuilder : public MeshBuilder
{
public:
	bool Build();
};

#endif