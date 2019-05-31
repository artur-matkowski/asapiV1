#ifndef _H_GAMEOBJECT
#define _H_GAMEOBJECT
#include <vector>
#include "Transformation.hpp"
#include "Materials.hpp"

#include "MeshBuilder.hpp"
#include "Texture.hpp"
#include "Colider.hpp"


using std::string;

class GameObject
{
	//std::string name;
	std::vector<ComponentBase*> Components;
	std::vector<GameObject*> Children;
	GameObject* Parent = 0;

	ComponentBase * mesh = 0;
	ComponentBase * texture = 0;
	ComponentBase * colider = 0;
	MaterialBase * mat = 0;

	Transformation transform;
	Transformation pivot;

	void OnAttach(GameObject * Parent);

	bool m_active = true;
	float m_ownOpacity = 1.0f;
	float m_reccusriveOpacity = 1.0f;

	
public:

	std::string name;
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

	void OnAwake();
	void Update(float deltaTime);

	string getName();
	string getPath();

	
	
	void SetActiveRecursivly(bool val)
	{
		m_active = val;

		for(std::vector<GameObject*>::iterator it = Children.begin(); it != Children.end(); ++it)
		{
			(*it)->SetActiveRecursivly(val);
		}
	}
	void SetActiveLocal(bool val)
	{
		m_active = val;
	}
	inline bool IsActive()
	{
		return m_active;
	}

	void SetOpacityRecursive(const float& opacity);
	void SetOpacityLocal(const float& opacity);

	GameObject* GetParrent();
};

#endif