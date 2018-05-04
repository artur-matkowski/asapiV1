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

};

#endif