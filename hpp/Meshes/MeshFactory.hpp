#ifndef MESHFACTORY
#define MESHFACTORY
#include "MeshData.hpp"

class MeshBuilderBase
{
public:
	virtual MeshData* BuildMesh() = 0;
};

class BoxMeshBuilder : public MeshBuilderBase
{
public:
	Vector3f size;
	MeshData* BuildMesh();
};

#endif