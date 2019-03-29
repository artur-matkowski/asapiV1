#ifndef _H_COMPONENTBASE
#define _H_COMPONENTBASE
#include <string>

using std::string;

enum ComponentType {CAMERA, MESH, TOGGLE, TEXTURE, GAUGE, MORPH, COLIDER, 
	MATERIAL, SLIDER, SLIMAK, FLAME, componentsCount};

class GameObject;

class ComponentBase
{
protected:
	GameObject * go = 0;
public:
	virtual ComponentType ComponentTypeID() = 0;

	void Init(GameObject & _go) { go = &_go; };

	virtual void OnAttach(GameObject & _go) { go = &_go; };
	virtual void OnAwake(){};

	virtual void Update(float deltaTime){};

	string getGoName();
	string getGoPath();
};


float lerp(float a, float b, float part);


#endif