#include "Toggle.hpp"

void Toggle::Init(GameObject & _go)
{
	LOG_DEBUG("..................init TOGLE................",0);

	go = &_go;

	FlatMesh builder(128, 64);
	Mesh* m = new Mesh;
	MeshFactory::Build(m, builder);

	GameObject* goON = new GameObject("togleOn");
	goON->AddComponent(m);

	go->AddChild(goON);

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

	go->AddChild(goOFF);

	goOFF->color = Vector3f(1.0, 1.0, 1.0);


	tex = new Texture("assets/togleOff.png");
	goOFF->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/togleOff.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	//go.GetTransformation().Move2DTo(Vector2f(256,0));


	OGLESYSTEMS::EventSystem.registerEvent(MOUSEEVENT, Toggle::OnMouseClicked, this);
}

void Toggle::OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Toggle* _this = (Toggle*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		Colider* colider = (Colider*)_this->go->GetColider();
		LOG_DEBUG("path: %s", _this->go->getPath().c_str());
		bool isPointed = colider->IsPointed((float)data->x, (float)data->y);

		if(isPointed)
		{
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);
			_this->Flip();
		}
		else
		{
			//LOG_DEBUG("togle mouse clicked event outside x:%d y:%d", data->x, data->y);
		}
	}

}


void Toggle::Update(float deltaTime)
{

}

void Toggle::Flip()
{
	go->GetChild(0)->SetVisible(isOn);
	go->GetChild(1)->SetVisible(!isOn);
	isOn = !isOn;
}