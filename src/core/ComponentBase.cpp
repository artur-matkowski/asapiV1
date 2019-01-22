#include "ComponentBase.hpp"

float lerp(float a, float b, float part)
{
	return (a * part + b * (1.0 - part));
}