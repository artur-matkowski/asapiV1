#ifndef SYSTEMBASE
#define SYSTEMBASE
#include "ObjectBase.hpp"



class SystemBase : public ObjectBase
{
public:
	virtual void update(float deltaSec) = 0;

	virtual void cleanUp() = 0;
};

#endif