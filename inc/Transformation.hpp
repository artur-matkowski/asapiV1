#ifndef _H_CAMERA
#define _H_CAMERA

#include "Types.hpp"


class  Transformation
{
	Vector3f position;
	Vector3f rotation;
	Vector3f scale;

public:
	 Transformation();
	~ Transformation();
	
	void Move(Vector3f diff);
	void Rotate(Vector3f diff);

	void Move2D(Vector2f diff);
	void Rotate2D(float angle);

	inline Vector3f Position()
	{
		return position;
	}
	inline Vector3f Rotation()
	{
		return rotation;
	}
};



#endif