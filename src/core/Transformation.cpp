#include "Transformation.hpp"
#include "glm.hpp"

Transformation::Transformation()
{

}

Transformation::~Transformation()
{
	
}

void Transformation::MoveBy(Vector3f diff)
{
	position += diff;
}

void Transformation::RotateBy(Vector3f diff)
{
	rotation += diff;
}

void Transformation::Move2DBy(Vector2f diff)
{
	position.x += diff.x;
	position.y += diff.y;
}
void Transformation::Rotate2DBy(float angle)
{
	rotation.z += angle;
}


void Transformation::MoveTo(Vector3f diff)
{
	position = diff;
}

void Transformation::RotateTo(Vector3f diff)
{
	rotation = diff;
}

void Transformation::Move2DTo(Vector2f diff)
{
	position.x = diff.x;
	position.y = diff.y;
}
void Transformation::Rotate2DTo(float angle)
{
	rotation.z = angle;
}


Transformation lerp(Transformation& A, Transformation& B, float val)
{
	Transformation ret;
	ret.MoveTo( glm::mix(A.Position(), B.Position(), val) );
	ret.RotateTo( glm::mix(A.Rotation(), B.Rotation(), val) );
	ret.MoveTo( glm::mix(A.Position(), B.Position(), val) );
	return ret;
}