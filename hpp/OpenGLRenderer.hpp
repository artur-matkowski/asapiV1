#ifndef OPENGLRENDERER
#define OPENGLRENDERER
#include "SystemBase.hpp"
#include "MeshData.hpp"
#include "Transform.hpp"

class OpenGLRenderer : public SystemBase 
{
public:
	virtual void Render(MeshData * meshData, Transform * transform);

	virtual bool init(ObjectInitDataBase * initData);

	virtual void update(float deltaSec);

	virtual void cleanUp();
};

#endif