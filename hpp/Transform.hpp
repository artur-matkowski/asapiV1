#ifndef TRANSFORM
#define TRANSFORM

#include "ObjectBase.hpp"
#include "Types.hpp"

using namespace std;

class Transform : public ObjectBase
{
	Vector3f position;
	Vector3f rotation;
	Vector3f scale;

public:
	Transform();
	bool init(ObjectInitDataBase * initData){};

	inline void Translate(Vector3f v)
	{
		Translate(v.x, v.y, v.z);
	}
	void Translate(float x, float y, float z);

	void Rotate(float xAngle, float yAngle, float zAngle);
	void Rotate(Vector3f axis, float angle);

	inline void Rescale(Vector3f v)
	{
		Rescale(v.x, v.y, v.z);
	}
	void Rescale(float x, float y, float z);

};

#endif