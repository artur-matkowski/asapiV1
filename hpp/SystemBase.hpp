#ifndef SYSTEMBASE
#define SYSTEMBASE
#include "ObjectBase.hpp"


class SystemInitDataBase : public ObjectInitDataBase
{

};

class SystemBase : public ObjectBase
{
public:
	virtual bool init(ObjectInitDataBase initData);

	virtual void update(float deltaSec);

	virtual void cleanUp();
};

#endif