#ifndef _H_GAMEOBJECT
#define _H_GAMEOBJECT
#include <vector>
#include "Transformation.hpp"
#include "Materials.hpp"

#include "MeshBuilder.hpp"
#include "Texture.hpp"
#include "Colider.hpp"

//Include OpenGL header files, so that we can use OpenGL
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

using std::string;

class GameObject
{
	std::string name;
	std::vector<ComponentBase*> Components;
	std::vector<GameObject*> Children;
	GameObject* Parent = 0;

	ComponentBase * mesh = 0;
	ComponentBase * texture = 0;
	ComponentBase * colider = 0;
	MaterialBase * mat = 0;

	Transformation transform;
	Transformation pivot;

	void SetParent(GameObject * Parent);

	bool visible = true;

public:
	Vector3f color;

	GameObject(string name = "NaN");
	~GameObject();

	void AddComponent(ComponentBase * component);
	ComponentBase* GetComponent(ComponentType);

	


	ComponentBase* GetMesh()
	{
		return mesh;
	}
	ComponentBase* GetTexture()
	{
		return texture;
	}
	ComponentBase* GetColider()
	{
		return colider;
	}
	MaterialBase* GetMaterial()
	{
		return mat;
	}

	Transformation& GetTransformation()
	{
		return transform;
	}
	Transformation& GetPivotTransformation()
	{
		return pivot;
	}

	void glRecursiveTransform();

	void AddChild(GameObject*);

	GameObject* GetChild(int i);
	int GetChildCount();

	void Init();
	void Update(float deltaTime);

	string getName();
	string getPath();

	
	
	void SetVisible(bool val)
	{
		visible = val;
	}
	bool IsVisible()
	{
		return visible;
	}
};

#endif