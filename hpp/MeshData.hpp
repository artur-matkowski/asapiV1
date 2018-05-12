#ifndef MESHDATA
#define MESHDATA
#include <vector>
#include "ObjectBase.hpp"
#include "Types.hpp"

using namespace std;

class MeshData : public ObjectBase
{
public:

	vector<Vector3f> vertecies;

	Vector3f color;

	MeshData();
	virtual bool init(ObjectInitDataBase* initData);
};

#endif