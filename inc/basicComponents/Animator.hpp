#ifndef H_Animator
#define H_Animatorlu
#include <vector>
#include <utility>
#include "GameObject.hpp"
#include "Types.hpp"

using std::vector;
using std::pair;

typedef float (*fAnimationCurveFunc)(float);
typedef void (*fAnimatorEvent)(void*);

template<typename T>
class Animator: public ComponentBase
{

	T inactive;
	T active;
	T* target = 0;

	float currentLerpVal = 0.0f;
	float targetLerpVal = 0.0f;
	float timer = 0.0;

	bool isDirty = false;
	bool awaitingAnimationStart = false;

	float delaySec = 0.0f;
	float tempo = 1.0;

	fAnimationCurveFunc animationFunc = 0;

	vector<pair<fAnimatorEvent, void*>> OnAnimationStart;
	vector<pair<fAnimatorEvent, void*>> OnAnimationFinish;

public:
	Animator(float initialAnimationState, float tempo = 1.0f, float delaySec = 0.0f);

	ComponentType ComponentTypeID()
	{
		return ANIMATOR;
	}

	void OnAttach(GameObject & _go);
	void OnAwake(){};

	void Update(float deltaTime);

	void SetAnimationStartDelay(float delay);
	void SetAnimationDuration(float duration);

	void TriggerAnimationStart(float inactiveActiveTargetTrasition);
	void TriggerAnimationStart(float inactiveActiveTargetTrasition, float delaySec);

	void SetInactivePropertieValue(const T& );
	void SetActivePropertieValue(const T& );
	void SetTargetPropertieReference( T* );

	void SetAnimationFunc(fAnimationCurveFunc func);


	void RegisterOnAnimationStart(fAnimatorEvent, void*);
	void UnregisterOnAnimationStart(fAnimatorEvent, void*);

	void RegisterOnAnimationFinish(fAnimatorEvent, void*);
	void UnregisterOnAnimationFinish(fAnimatorEvent, void*);

};

#ifndef PI
#define PI 3.1415926545
#endif


float easeInSine( float t );

float easeOutSine( float t );

float easeInOutSine( float t );

float easeInQuad( float t );

float easeOutQuad( float t );

float easeInOutQuad( float t ) ;

float easeInCubic( float t );

float easeOutCubic( float t ) ;

float easeInOutCubic( float t );

float easeInQuart( float t );

float easeOutQuart( float t );

float easeInOutQuart( float t );

float easeInQuint( float t );

float easeOutQuint( float t );

float easeInOutQuint( float t );

float easeInExpo( float t );

float easeOutExpo( float t );

float easeInOutExpo( float t );

float easeInCirc( float t );

float easeOutCirc( float t );

float easeInOutCirc( float t );

float easeInBack( float t );

float easeOutBack( float t );

float easeInOutBack( float t );

float easeInElastic( float t );

float easeOutElastic( float t );

float easeInOutElastic( float t );

float easeInBounce( float t ) ;

float easeOutBounce( float t );

float easeInOutBounce( float t );

#endif
