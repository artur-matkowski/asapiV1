#include "Transformation.hpp"
#include "glm.hpp"
#include "OgleSystems.hpp"
#include "glm/gtx/string_cast.hpp"

Transformation::Transformation()
{
	model = glm::mat4(1.0f);

	model = glm::translate(model, localPosition * glm::vec3(1.0f, -1.0f, 1.0f));
	model = glm::rotate(model, localRotation.y, glm::vec3(0.0, 1.0, 0.0));
	model = glm::rotate(model, localRotation.x, glm::vec3(1.0, 0.0, 0.0));
	model = glm::rotate(model, localRotation.z, glm::vec3(0.0, 0.0, 1.0));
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

void Transformation::SetPivot(Vector3f v)
{
	localPivot = v;

	UpdateTransform();	
}

void Transformation::UpdateTransform()
{
	model = parent!=0 ? parent->model : glm::mat4(1.0f);

	model = glm::translate(model, localPosition * glm::vec3(1.0f, -1.0f, 1.0f));
	model = glm::translate(model, localPivot * glm::vec3(1.0f, -1.0f, 1.0f));
	model = glm::rotate(model, localRotation.y, glm::vec3(0.0, 1.0, 0.0));
	model = glm::rotate(model, localRotation.x, glm::vec3(1.0, 0.0, 0.0));
	model = glm::rotate(model, localRotation.z, glm::vec3(0.0, 0.0, 1.0));
	model = glm::translate(model, localPivot * glm::vec3(-1.0f, 1.0f, -1.0f));

	modelView = model * OGLESYSTEMS::getRenderer()->getViewMatrix();

	for(int i=0; i<children.size(); ++i)
	{
		children[i]->UpdateTransform();
	}

	//std::cout<<"\nTransformation matrix update: " << glm::to_string(modelView)<<std::endl;
}
void Transformation::AddChild(Transformation* child)
{
	children.push_back(child);

	//LOG_DEBUG(" Transformation::AddChild ", 0);

	//child->SetParent(this);
	UpdateTransform();	
}

Transformation lerp(Transformation& A, Transformation& B, float val)
{
	Transformation ret;
	ret.MoveTo( glm::mix(A.Position(), B.Position(), val) );
	ret.RotateTo( glm::mix(A.Rotation(), B.Rotation(), val) );
	ret.MoveTo( glm::mix(A.Position(), B.Position(), val) );
	return ret;
}