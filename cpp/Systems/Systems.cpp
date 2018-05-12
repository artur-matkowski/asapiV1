#include "Systems/Systems.hpp"
#include <stdlib.h>     /* srand, rand */
#include <time.h>       /* time */

Systems* Systems::m_ref = new Systems();

bool Systems::init(SystemsInitData * initData)
{
	srand (time(NULL));

	m_ref->m_rendererSystem = new OpenGLRenderer();
}

void Systems::run()
{

}

void Systems::cleanUp()
{

}


Systems::Systems()
{

}

Systems::~Systems()
{

}


OpenGLRenderer& Systems::getRendererSystem()
{
	return * Systems::m_ref->m_rendererSystem;
}