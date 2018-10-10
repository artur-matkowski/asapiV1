

#ifndef _H_TYPES
#define _H_TYPES

class Vector3f
{
public:

	union
	{
		float x, r;
	};

	union 
	{
		float y, g;
	};

	union 
	{
		float z, b;
	};

	Vector3f();
	Vector3f(float a, float b, float c);
};

#endif