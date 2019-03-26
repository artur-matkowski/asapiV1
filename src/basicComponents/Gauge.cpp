#include "Gauge.hpp"
#include <stdlib.h>     /* srand, rand */
#include <time.h>       /* time */

GameObject* CreateGO(float width, float height, std::string pngFilename, GameObject * parent, string name)
{

	GameObject* gui = new GameObject(name);

	parent->AddChild(gui);

	gui->AddComponent(new TexturedMaterial(pngFilename.c_str()));
	
	return gui;
}

void Gauge::OnAttach(GameObject & _go)
{
	go = &_go;

	GameObject* bg 			= CreateGO(256, 256, "assets/gaugeBody.png", go, "gaugeBody");
	GameObject* glass 		= CreateGO(256, 256, "assets/glass.png", go, "glass");
	GameObject* needle 		= CreateGO(256, 256, "assets/needle.png", go, "needle");
	GameObject* halfGauge 	= CreateGO(256, 256, "assets/halfGauge.png", go, "halfGauge");

	go->GetChild(2)->GetPivotTransformation().Move2DBy(Vector2f(128.0f, 176.0f));
	srand (time(NULL));
}

void Gauge::Update(float deltaTime)
{
	float currentAngle = go->GetChild(2)->GetTransformation().Rotation2D();
	if(targetVal - currentAngle < 1.0f && targetVal - currentAngle > -1.0f)
	{
		targetVal = rand() % 140;
	}

	go->GetChild(2)->GetTransformation().Rotate2DTo(lerp(targetVal, currentAngle, deltaTime * 3.0));
}