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

	virtual bool IsPointed(const glm::vec2& mousePos, glm::vec2& coliderRelativePos) = 0;
	virtual void Render() = 0;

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

	bool IsPointed(const glm::vec2& mousePos, glm::vec2& coliderRelativePos);
	void Render();

};

class BoxColider : public Colider
{
protected:
	Vector2f 	straightA;
	float 		dA;
	Vector2f 	straightB;
	float 		dB;

public:
	void OnAttach(GameObject &);

	//rownania prostych przechodza przez (0.0, 0.0) i pkt straightX
	BoxColider(const Vector2f & straightA, const float & dA, const Vector2f & straightB, const float & dB);

	bool IsPointed(const glm::vec2& mousePos, glm::vec2& coliderRelativePos);
	void Render();

};



#endif