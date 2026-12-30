#pragma once
#include "Script.h"
#include "CommonStructs.h"

class EntityBase : public Script
{
public:
	void OnDestroy() override {}

	void LoadXML(Bulb::XMLElement compElem) override {}

	void SaveXML(Bulb::XMLElement compElem) override {}

	virtual void TakeDamage(int damage) {}
	Transform* GetCenterTransform() { return _centerTransform; }
	virtual void HitDelay() {}

protected:
	virtual void AnimationEventListener(AnimationEvent event) {}

public:
	GameObjectHandle targetObj;
	GameObject* GetTargetObject() const;
	Transform* GetTargetTransform() const;

protected:
	GameObject* _gameObject = nullptr;
	Transform* _transform = nullptr;
	Transform* _centerTransform = nullptr;
	Transform* _headTransform = nullptr;
	Animator* _animator = nullptr;
	CharacterController* _controller = nullptr;

	int _healthMax = 100;
	int _health = 100;

	AttackInfo _attackInfo;

	bool _isOnHitDelay = false;
	float _hitDelayTime = 0.0f;
};
