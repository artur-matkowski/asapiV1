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
};



#endif