#include "BiStableButton.hpp"


void BiStableButton::OnAttach(GameObject & _go)
{
	go = &_go;

	OGLESYSTEMS::EventSystem.registerEvent(MOUSEEVENT, BiStableButton::OnMouseClicked, this);
}

void BiStableButton::OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	BiStableButton* _this = (BiStableButton*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		Colider* colider = (Colider*)_this->go->GetColider();
		//LOG_DEBUG("path: %s", _this->go->getPath().c_str());
		bool isPointed = colider->IsPointed((float)data->x, (float)data->y);

		if(isPointed)
		{
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);
			_this->mut.lock();
			bool state = _this->isOn = !_this->isOn;
			_this->mut.unlock();

			for(int i=0; i<_this->m_OnGuiFlipEventList.size(); ++i)
			{
				_this->m_OnGuiFlipEventList[i].first(state, _this->m_OnGuiFlipEventList[i].second);
			}
		}
		else
		{
			//LOG_DEBUG("togle mouse clicked event outside x:%d y:%d", data->x, data->y);
		}
	}
}

void BiStableButton::Update(float deltaTime)
{
	mut.lock();
	bool refresh = needEventInfoke;
	mut.unlock();

	if(refresh)
	{
		for(int i=0; i<this->m_OnCodeFlipEventList.size(); ++i)
		{
			this->m_OnCodeFlipEventList[i].first(isOn, this->m_OnCodeFlipEventList[i].second);
		}
		mut.lock();
		needEventInfoke = false;
		mut.unlock();
	}
}

void BiStableButton::PushOnGuiToggleFunc(OnFlipFunc func, void* arg)
{
	m_OnGuiFlipEventList.push_back(pair<OnFlipFunc, void*>(func, arg));
}
void BiStableButton::PushOnCodeToggleFunc(OnFlipFunc func, void* arg)
{
	m_OnCodeFlipEventList.push_back(pair<OnFlipFunc, void*>(func, arg));
}

void BiStableButton::SetState(bool state)
{
	isOn = state;
	for(int i=0; i<this->m_OnCodeFlipEventList.size(); ++i)
	{
		this->m_OnCodeFlipEventList[i].first(state, this->m_OnCodeFlipEventList[i].second);
	}
}


void BiStableButton::SetState_ThSafe(bool state)
{
	mut.lock();
	isOn = state;
	mut.unlock();
}

bool BiStableButton::GetState_ThSafe()
{
	bool ret;
	mut.lock();
	ret = isOn;
	mut.unlock();

	return ret;
}
