#include "Systems.hpp"

Systems* Systems::m_ref = new Systems();

bool Systems::init(SystemsInitData * initData)
{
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