#ifndef _H_MESHBUILDER
#define _H_MESHBUILDER
#include "Mesh.hpp"
#include <string.h>
#include <vector>


class MeshBuilder
{
public:
	Vector3f ** Vertecies;
	int* VerteciesCount;

	Vector3f ** Normals;
	int* NormalsCount;

	Vector2f ** UVs;
	int * UVsCount;

	int ** TriangleNormals;
	int ** Triangles;
	int * TrianglesCount;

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
		
		builder.UVs = &(mesh->UVs);
		builder.UVsCount = &(mesh->UVsCount);

		builder.Triangles = &(mesh->Triangles);
		builder.TriangleNormals = &(mesh->TriangleNormals);
		builder.TrianglesCount = &(mesh->TrianglesCount);

		return builder.Build();
	}
};


class BoxBuilder : public MeshBuilder
{
public:
	bool Build();
};


class TrapezoidBuilder : public MeshBuilder
{
public:
	bool Build();
};

class FlatMesh : public MeshBuilder
{
	float _stopX;
	float _stopY;

	float _startX;
	float _startY;


	float _UVstartX;
	float _UVstartY;

	float _UVstopX;
	float _UVstopY;
public:
	FlatMesh(float width, float height);
	FlatMesh(float startX, float startY, float stopX, float stopY);
	void OverrideUvTange(float UVstartX, float UVstartY, float UVstopX, float UVstopY);
	bool Build();
};


class SphereBuilder : public TrapezoidBuilder
{
	std::vector<Vector3f> * newVertecies;
	std::vector<int> * newTriangles;

	std::vector<Vector3f> * otherNewVertecies;
	std::vector<int> * otherNewTriangles;

	float radius = 1.0f;
	int subdivisions = 3;


	void SplitTriangle(int a, int b, int c);

	void DevideMesh();

public:
	SphereBuilder(float raius = 1.0f, int subdivisions = 3);

	bool Build();
};

#endif