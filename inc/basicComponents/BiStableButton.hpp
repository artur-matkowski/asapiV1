#ifndef H_BiStableButton
#define H_BiStableButton
#include <mutex>
#include <vector>
#include "GameObject.hpp"
#include "OgleSystems.hpp"

using std::pair;
using std::vector;
using std::mutex;

typedef void (*OnFlipFunc)(bool state, void* arg);

class BiStableButton: public ComponentBase
{
	bool isOn = false;
	bool needEventInfoke = false;

	vector<pair<OnFlipFunc, void*>> m_OnGuiFlipEventList;
	vector<pair<OnFlipFunc, void*>> m_OnCodeFlipEventList;

	mutex mut;
public:

	ComponentType ComponentTypeID()
	{
		return BISTABLEBUTTON;
	}

	void OnAttach(GameObject &);

	void Update(float deltaTime);

	static void OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );

	void PushOnGuiToggleFunc(OnFlipFunc func, void* arg);
	void PushOnCodeToggleFunc(OnFlipFunc func, void* arg);

	void SetState_ThSafe(bool state);
	void SetState(bool state);
	bool GetState_ThSafe();
};

#endif
