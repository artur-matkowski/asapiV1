#ifndef TYPES
#define TYPES
#include "glm.hpp"

template <typename T>
struct Vector2
{
	union 
	{
		T x, a;
	};
	union
	{
		T y, b;
	};
};

template <typename T>
struct Vector3
{
	union 
	{
		T x, r;
	};
	union
	{
		T y, g;
	};
	union
	{
		T z, b;
	};
};

typedef glm::tvec2<float> Vector2f;
typedef glm::tvec3<float> Vector3f;

#endif