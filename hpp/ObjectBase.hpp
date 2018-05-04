#ifndef OBJECTBASE
#define OBJECTBASE


class ObjectInitDataBase
{
	
};

class ObjectBase
{
public:
	virtual bool init(ObjectInitDataBase * initData) = 0;
};

#endif