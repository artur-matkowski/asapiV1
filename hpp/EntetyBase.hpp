#ifndef ENTETYBASE
#define ENTETYBASE
#include "ObjectBase.hpp"


class EntetyBaseInitData : public ObjectInitDataBase
{

};

class EntetyBase : public ObjectBase
{
public:

	virtual bool init(ObjectInitDataBase * initData);

	virtual void update(float deltaSec);

	virtual void cleanUp();
};

#endif