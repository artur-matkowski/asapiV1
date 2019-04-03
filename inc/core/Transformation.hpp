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
	~Transformation();
	
	void MoveBy(Vector3f diff);
	void RotateBy(Vector3f diff);

	void Move2DBy(Vector2f diff);
	void Rotate2DBy(float angle);


	void MoveTo(Vector3f diff);
	void RotateTo(Vector3f diff);
	void ScaleTo(Vector3f diff);

	void Move2DTo(Vector2f diff);
	void Rotate2DTo(float angle);


	inline Vector3f Position()
	{
		return position;
	}
	inline Vector3f Rotation()
	{
		return rotation;
	}

	inline float Rotation2D()
	{
		return rotation.z;
	}
};

Transformation lerp(Transformation& A, Transformation& B, float val);



#endif