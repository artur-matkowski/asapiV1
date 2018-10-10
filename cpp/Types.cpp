#include "Types.hpp"

Vector3f::Vector3f()
{
	this->x = 0.0f;
	this->y = 0.0f;
	this->z = 0.0f;
}


Vector3f::Vector3f(float a, float b, float c)
{
	this->x = a;
	this->y = b;
	this->z = c;
}