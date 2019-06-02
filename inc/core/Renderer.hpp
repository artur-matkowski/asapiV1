#ifndef H_Renderer
#define H_Renderer
#include "GameObject.hpp"

class Renderer
{
	float m_width, m_height;

	glm::mat4 View = glm::lookAt(
	    glm::vec3(0.0f ,0.0f ,-5.0f ), // Camera is at (4,3,3), in World Space
	    glm::vec3(0.0f ,0.0f ,0.0f), // and looks at the origin
	    glm::vec3(0.0f ,-1.0f ,0.0f)  // Head is up (set to 0,-1,0 to look upside-down)
	    );

	glm::mat4 Projection;

	void UpdateProjectionMatrix();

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

		UpdateProjectionMatrix();
	}

	const glm::mat4& getViewMatrix() const
	{
		return View;
	}
};

#endif
