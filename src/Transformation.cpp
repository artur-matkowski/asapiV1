#include "Transformation.hpp"

Transformation::Transformation()
{

}

Transformation::~Transformation()
{
	
}

void Transformation::Move(Vector3f diff)
{
	position += diff;
}

void Transformation::Rotate(Vector3f diff)
{
	rotation += diff;
}

void Transformation::Move2D(Vector2f diff)
{
	position.x += diff.x;
	position.y += diff.y;
}
void Transformation::Rotate2D(float angle)
{
	rotation.z += angle;
}