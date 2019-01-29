#ifndef H_Renderer
#define H_Renderer
#include "GameObject.hpp"

class Renderer
{
	float m_width, m_height;

public:

	Renderer(float width, float height);

	void Render3D(GameObject & go);

	void Render2D(GameObject & go);

	float GetWidth()
	{
		return m_width;
	}
	float GetHeight()
	{
		return m_height;
	}

	void setResolution(float width, float height)
	{
		m_width = width;
		m_height = height;
	}
};

#endif
