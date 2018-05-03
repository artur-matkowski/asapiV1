#ifndef TYPES
#define TYPES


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

typedef Vector2<float> Vector2f;
typedef Vector3<float> Vector3f;

#endif