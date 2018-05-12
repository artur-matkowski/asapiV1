#include "Meshes/MeshFactory.hpp"

MeshData* BoxMeshBuilder::BuildMesh()
{
	MeshData* ret = new MeshData;

	Vector3f tmp = size;	
	ret->vertecies.push_back(tmp);


	tmp.x = -size.x;
	tmp.y = size.y;
	tmp.z = size.z;
	ret->vertecies.push_back(tmp);


	tmp.x = -size.x;
	tmp.y = -size.y;
	tmp.z = size.z;
	ret->vertecies.push_back(tmp);


	tmp.x = size.x;
	tmp.y = -size.y;
	tmp.z = size.z;
	ret->vertecies.push_back(tmp);


	tmp.x = size.x;
	tmp.y = size.y;
	tmp.z = -size.z;
	ret->vertecies.push_back(tmp);


	tmp.x = -size.x;
	tmp.y = size.y;
	tmp.z = -size.z;
	ret->vertecies.push_back(tmp);


	tmp.x = -size.x;
	tmp.y = -size.y;
	tmp.z = -size.z;
	ret->vertecies.push_back(tmp);


	tmp.x = size.x;
	tmp.y = -size.y;
	tmp.z = -size.z;
	ret->vertecies.push_back(tmp);
}