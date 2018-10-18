#ifndef _H_GAMEOBJECT
#define _H_GAMEOBJECT
#include <vector>
#include "Transformation.hpp"
#include "MeshBuilder.hpp"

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
		glTranslatef(transform.Position().x, transform.Position().y, transform.Position().z); 
		glRotatef(transform.Rotation().y, 0.0f, 1.0f, 0.0f);
		glRotatef(transform.Rotation().x, 1.0f, 0.0f, 0.0f);
		glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);

		for(int i=0; i<Components.size(); ++i)
		{
			if(Components[i]->ComponentTypeID() == MESH)
			{
				((Mesh*)Components[i])->Render();
			}
		}

		glPopMatrix(); 
	}
};

#endif