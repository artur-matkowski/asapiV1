#include "Gauge.hpp"
#include <stdlib.h>     /* srand, rand */
#include <time.h>       /* time */

GameObject* CreateGO(float width, float height, std::string pngFilename, GameObject * parent, string name)
{
	FlatMesh builder(width, height);
	Mesh* m = new Mesh;
	MeshFactory::Build(m, builder);

	GameObject* gui = new GameObject(name);
	gui->AddComponent(m);

	parent->AddChild(gui);


	//gui->AddComponent(new Mesh2D(width, height));
	gui->color = Vector3f(1.0, 1.0, 1.0);


	Texture* tex = new Texture(pngFilename);
	gui->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", pngFilename.c_str());
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	return gui;
}

void Gauge::Init(GameObject & go)
{
	GameObject* bg 			= CreateGO(256, 256, "assets/gaugeBody.png", &go, "gaugeBody");
	GameObject* glass 		= CreateGO(256, 256, "assets/glass.png", &go, "glass");
	GameObject* needle 		= CreateGO(256, 256, "assets/needle.png", &go, "needle");
	GameObject* halfGauge 	= CreateGO(256, 256, "assets/halfGauge.png", &go, "halfGauge");

	go.GetChild(2)->GetPivotTransformation().Move2DBy(Vector2f(128.0f, 176.0f));
	srand (time(NULL));
}

float lerp(float a, float b, float part)
{
	return (a * part + b * (1.0 - part));
}

void Gauge::Update(GameObject & go, float deltaTime)
{
	float currentAngle = go.GetChild(2)->GetTransformation().Rotation2D();
	if(targetVal - currentAngle < 1.0f && targetVal - currentAngle > -1.0f)
	{
		targetVal = rand() % 140;
	}
	go.GetChild(2)->GetTransformation().Rotate2DTo(lerp(currentAngle, targetVal, 0.9f));
}