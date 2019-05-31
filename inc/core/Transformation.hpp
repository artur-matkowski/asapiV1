#ifndef _H_CAMERA
#define _H_CAMERA
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Types.hpp"


class  Transformation
{
	Vector3f localPosition = glm::vec3(0.0f);
	Vector3f localPivot = glm::vec3(0.0f);
	Vector3f localRotation = glm::vec3(0.0f);
	Vector3f localScale = glm::vec3(1.0f);

	Vector3f globalPosition;
	Vector3f globalRotation;
	Vector3f globalScale;

	glm::mat4 model = glm::mat4(1.0f);
	glm::mat4 modelView;


	Transformation* parent = 0;
	std::vector<Transformation*> children;

	void UpdateTransform();
	void AddChild(Transformation* child);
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

	void SetPivot(Vector3f v);


	inline Vector3f Position()
	{
		return localPosition;
	}
	inline Vector3f Rotation()
	{
		return localRotation;
	}

	inline float Rotation2D()
	{
		return localRotation.z;
	}

	inline void SetParent(Transformation* _parent)
	{
		parent = _parent;
		UpdateTransform();
	}

	inline glm::mat4* GetModelViewMatrix()
	{
		return &modelView;
	}
	inline glm::mat4* GetModelMatrix()
	{
		return &model;
	}


};

Transformation lerp(Transformation& A, Transformation& B, float val);



#endif