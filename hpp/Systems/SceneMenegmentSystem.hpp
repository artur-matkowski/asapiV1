#ifndef SCENEMENEGMENTSYSTEM
#define SCENEMENEGMENTSYSTEM
#include "Systems/SystemBase.hpp"
#include "GameObject.hpp"


class SceneMenegmentSystemInitData : public ObjectInitDataBase
{
public:
	GameObject* currentScene;
};

class SceneMenegmentSystem : public SystemBase 
{
	GameObject* currentScene;
public:
	SceneMenegmentSystem();

	virtual bool init(ObjectInitDataBase * initData) = 0;

	virtual void update(float deltaSec) = 0;

	virtual void cleanUp() = 0;

};

#endif