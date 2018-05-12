#ifndef OPENGLRENDERER
#define OPENGLRENDERER
#include "Systems/SystemBase.hpp"
#include "MeshData.hpp"
#include "Transform.hpp"

class OpenGLRenderer : public SystemBase 
{
public:
	virtual void DoTransform(Transform * transform);
	virtual void DeTransform(Transform * transform);
	virtual void Render(MeshData * meshData);

	virtual bool init(ObjectInitDataBase * initData);

	virtual void update(float deltaSec);

	virtual void cleanUp();
};

#endif