#include "Toggle.hpp"


void Toggle::Init(GameObject & go)
{
	FlatMesh builder(128, 64);
	Mesh* m = new Mesh;
	MeshFactory::Build(m, builder);

	GameObject* goON = new GameObject("togleOn");
	goON->AddComponent(m);

	go.AddChild(goON);

	goON->color = Vector3f(1.0, 1.0, 1.0);


	Texture* tex = new Texture("assets/togleOn.png");
	goON->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/togleOn.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();


///////////////////////

	GameObject* goOFF = new GameObject("togleOff");
	goOFF->AddComponent(m);

	go.AddChild(goOFF);

	goOFF->color = Vector3f(1.0, 1.0, 1.0);


	tex = new Texture("assets/togleOff.png");
	goOFF->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/togleOff.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	go.GetTransformation().Move2DTo(Vector2f(256,0));

}


void Toggle::Update(GameObject & go, float deltaTime)
{
	go.GetChild(0)->SetVisible(isOn);
	go.GetChild(1)->SetVisible(!isOn);
	isOn = !isOn;
}