#include "AdditionalMathFunctions.hpp"
#include "../ExternalLibs/glm/glm.hpp"



float lerp(const float&  a, const float&  b, const float&  wieght)
{
	return glm::mix(a, b, wieght);
}


Vector3f lerp(const Vector3f& a, const Vector3f& b, const float&  wieght)
{
	return glm::mix(a, b, wieght);
}

Vector2f lerp(const Vector2f& a, const Vector2f& b, const float&  wieght)
{
	return glm::mix(a, b, wieght);
}