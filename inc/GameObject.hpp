#ifndef _H_GAMEOBJECT
#define _H_GAMEOBJECT
#include <vector>
#include "Transformation.hpp"
#include "MeshBuilder.hpp"
#include "Mesh2D.hpp"


//Include OpenGL header files, so that we can use OpenGL
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

class GameObject
{
	std::vector<ComponentBase*> Components;

public:
	Transformation transform;

	GameObject();
	~GameObject();

	void AddComponent(ComponentBase * component);

	void Render()
	{
		glPushMatrix();

		for(int i=0; i<Components.size(); ++i)
		{
			if(Components[i]->ComponentTypeID() == MESH)
			{
				((Mesh*)Components[i])->Render(transform);
			}
		}

		glPopMatrix(); 
	}

	void Render2D()
	{
		glPushMatrix();

		for(int i=0; i<Components.size(); ++i)
		{
			if(Components[i]->ComponentTypeID() == MESH2D)
			{
				((Mesh2D*)Components[i])->Render2D(transform);
			}
		}

		glPopMatrix(); 
	}
};

#endif