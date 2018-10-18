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