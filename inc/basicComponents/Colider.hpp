#ifndef H_COLIDER
#define H_COLIDER
#include "GameObject.hpp"
#include <math.h> 

class Colider : public ComponentBase
{
protected:	
	Vector2f World2ScreenSpace(const Vector3f &);
public:
	ComponentType ComponentTypeID()
	{
		return COLIDER;
	}

	virtual void Init(GameObject &);
	virtual void Update(float deltaTime) {};

	virtual bool IsPointed(float mouseX, float mouseY) = 0;
	virtual void getReletivePointerCoords(float mouseX, float mouseY, float & coliderX, float coliderY) = 0;
	virtual void Render() = 0;
};

class CircleColider : public Colider
{
protected:
	Vector3f position;
	float radius;
	int num_segments;
public:
	void Init(GameObject &);
	CircleColider(const Vector3f & _position, const float & _radius);

	bool IsPointed(float mouseX, float mouseY);
	void getReletivePointerCoords(float mouseX, float mouseY, float & coliderX, float coliderY)
	{
		coliderX = nan("");
		coliderY = nan("");
	};
	void Render();
};

class BoxColider : public Colider
{
protected:
	Vector3f boxOrigin;
	Vector3f boxEnd;
	float boxWidth;
public:
	void Init(GameObject &);
	BoxColider(const Vector3f & boxOrigin, const Vector3f & boxEnd, const float & boxWidth);

	bool IsPointed(float mouseX, float mouseY);
	void getReletivePointerCoords(float mouseX, float mouseY, float & coliderX, float coliderY);
	void Render();
};



#endif