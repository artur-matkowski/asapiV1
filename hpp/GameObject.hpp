#ifndef GAMEOBJECT
#define GAMEOBJECT
#include <vector>
#include "Transform.hpp"
#include "MeshData.hpp"
#include "EntetyBase.hpp"

using namespace std;

class GameObject;

class GameObjetInitData : public ObjectInitDataBase
{
public:
	Transform * transform;
	MeshData * meshData;
	vector<GameObject*> * children;

	GameObjetInitData();
};

class GameObject : public EntetyBase
{
	Transform* transform;
	MeshData* meshData;

	vector<GameObject*> children;

public:
	GameObject();


	virtual bool init(ObjectInitDataBase * initData);

	virtual void update(float deltaSec);

	virtual void cleanUp();
};

#endif