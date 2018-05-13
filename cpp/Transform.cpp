#include "Transform.hpp"
#include "glm.hpp"

Transform::Transform()
{
	position.x = 0;
	position.y = 0;
	position.z = 0;

	rotation.x = 0;
	rotation.y = 0;
	rotation.z = 0;

	scale.x = 1;
	scale.y = 1;
	scale.z = 1;
}

void Transform::Translate(float x, float y, float z)
{
	
}

void Transform::Rotate(float xAngle, float yAngle, float zAngle)
{
	
}
void Transform::Rotate(Vector3f axis, float angle)
{
	
}


void Transform::Rescale(float x, float y, float z)
{
	
}