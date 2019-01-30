#include "Toggle.hpp"
#include "morph.hpp"

void Toggle::Init(GameObject & _go)
{
	LOG_DEBUG("..................init TOGLE................",0);
	Texture* tex;

	go = &_go;

	FlatMesh builder(128, 64);
	FlatMesh minimalOff(128, 64, 96, 0);
	minimalOff.OverrideUvTange(0.75, 0.0, 1.0, 1.0);
	FlatMesh minimalOn(32, 64);
	minimalOn.OverrideUvTange(0.0, 0.0, 0.25, 1.0);

	Mesh* m = new Mesh;
	Mesh* minOn = new Mesh;
 	Mesh* minOff = new Mesh;
	MeshFactory::Build(m, builder);
	MeshFactory::Build(minOn, minimalOn);
	MeshFactory::Build(minOff, minimalOff);


	GameObject* goON = new GameObject("togleOn");
	goON->AddComponent(m);

	go->AddChild(goON);

	goON->color = Vector3f(1.0, 1.0, 1.0);


	tex = new Texture("assets/togleOn.png");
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

	///////////////////////

	morphOff = new Morph();
	go->AddComponent(morphOff);
	morphOff->SetMorph0(*minOff);
	morphOff->SetMorph1(*m);
	morphOff->SetTargetMorph(m);


	morphOn = new Morph();
	go->AddComponent(morphOn);
	morphOn->SetMorph0(*m);
	morphOn->SetMorph1(*minOn);
	morphOn->SetTargetMorph(m);
	

/*
	go->GetChild(0)->SetVisible(false);
	go->GetChild(1)->SetVisible(true);
*/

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
	if(transition > 1.0 && isOn)
	{
		transition = 1.0;
		isMorphing = false;
	}
	else if(isOn && isMorphing)
	{
		transition += 0.05;
	}

	if(transition < 0.00 && !isOn)
	{
		transition = 0.0;
		isMorphing = false;
	}
	else if(!isOn && isMorphing)
	{
		transition -= 0.05;
	}

	if(isMorphing)
	{
		LOG_DEBUG("morphing to %f", transition);
		morphOff->DoMorph(transition);
		morphOn->DoMorph(transition);
	}

}

void Toggle::Flip()
{
	isOn = !isOn;
	isMorphing = true;
}