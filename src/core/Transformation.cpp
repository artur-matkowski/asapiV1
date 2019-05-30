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
	localPosition += diff;

	UpdateTransform();
}

void Transformation::RotateBy(Vector3f diff)
{
	localRotation += diff;

	UpdateTransform();
}

void Transformation::Move2DBy(Vector2f diff)
{
	localPosition.x += diff.x;
	localPosition.y += diff.y;

	UpdateTransform();
}
void Transformation::Rotate2DBy(float angle)
{
	localRotation.z += angle;

	UpdateTransform();
}


void Transformation::MoveTo(Vector3f diff)
{
	localPosition = diff;

	UpdateTransform();
}

void Transformation::RotateTo(Vector3f diff)
{
	localRotation = diff;

	UpdateTransform();
}

void Transformation::Move2DTo(Vector2f diff)
{
	localPosition.x = diff.x;
	localPosition.y = diff.y;

	UpdateTransform();
}
void Transformation::Rotate2DTo(float angle)
{
	localRotation.z = angle;

	UpdateTransform();
}
void Transformation::UpdateTransform()
{
	trans = parent!=0 ? parent->trans : glm::mat4(1.0f);

	trans = glm::translate(trans, localPosition * glm::vec3(1.0f, -1.0f, 1.0f));
	trans = glm::rotate(trans, localRotation.y, glm::vec3(0.0, 1.0, 0.0));
	trans = glm::rotate(trans, localRotation.x, glm::vec3(1.0, 0.0, 0.0));
	trans = glm::rotate(trans, localRotation.z, glm::vec3(0.0, 0.0, 1.0));

	for(int i=0; i<children.size(); ++i)
	{
		children[i]->UpdateTransform();
	}

}

Transformation lerp(Transformation& A, Transformation& B, float val)
{
	Transformation ret;
	ret.MoveTo( glm::mix(A.Position(), B.Position(), val) );
	ret.RotateTo( glm::mix(A.Rotation(), B.Rotation(), val) );
	ret.MoveTo( glm::mix(A.Position(), B.Position(), val) );
	return ret;
}