#ifndef H_COLIDER
#define H_COLIDER
#include "GameObject.hpp"
#include <math.h> 

Vector2f World2ScreenSpace(const Vector3f &);


class Colider : public ComponentBase
{
protected:	
public:
	ComponentType ComponentTypeID()
	{
		return COLIDER;
	}

	virtual void OnAttach(GameObject &);
	virtual void Update(float deltaTime) {};

	virtual bool IsPointed(float mouseX, float mouseY) = 0;
	virtual void Render() = 0;

	virtual Vector2f GetCursorRelativeInsidePosition(float mouseX, float mouseY) = 0;
};

class CircleColider : public Colider
{
protected:
	Vector3f position;
	float radius;
	int num_segments;
public:
	void OnAttach(GameObject &);
	CircleColider(const Vector3f & _position, const float & _radius);

	bool IsPointed(float mouseX, float mouseY);
	void Render();

	Vector2f GetCursorRelativeInsidePosition(float mouseX, float mouseY);
};

class BoxColider : public Colider
{
protected:
	Vector3f boxOrigin;
	Vector3f boxEnd;
	float boxWidth;
public:
	void OnAttach(GameObject &);
	BoxColider(const Vector3f & boxOrigin, const Vector3f & boxEnd, const float & boxWidth);

	bool IsPointed(float mouseX, float mouseY);
	void Render();

	Vector2f GetCursorRelativeInsidePosition(float mouseX, float mouseY);
};



#endif