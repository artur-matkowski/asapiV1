#ifndef SYSTEMBASE
#define SYSTEMBASE

#include "ObjectBase.hpp"

class SystemsInitData
{

};

class Systems
{



	static Systems* m_ref;

public:


	static bool init(SystemsInitData * initData);

	static void run();

	static void cleanUp();



	~Systems();
private:
	Systems();
};

#endif