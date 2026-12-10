#pragma once
#include "EntityBase.h"
#include "BaseState.h"
#include "CommonStructs.h"

enum class BossState
{
	IDLE,
	WALK,
	ATTACK,
	DEATH
};

class BossScript : public EntityBase
{
	enum class MovingDirection {
		FRONT,
		LEFT,
		RIGHT
	};

	class IdleState : public BaseState<BossScript> {
	public:
		void StateStart(BossScript* owner) override;
		void StateUpdate(BossScript* owner) override;
	};

	class TrackWalkState : public BaseState<BossScript> {
	public:
		void StateStart(BossScript* owner) override;
		void StateUpdate(BossScript* owner) override;
	private:
		float patternTime;
		MovingDirection movingDir;
	};

	class AttackState : public BaseState<BossScript> {
	public:
		void StateStart(BossScript* owner) override;
		void StateUpdate(BossScript* owner) override;
	private:
		int _patternIdx;
		bool _isAttackStarted;
	};

	class DeathState : public BaseState<BossScript> {
	public:
		void StateStart(BossScript* owner) override;
	};

public:
	~BossScript();

	void Init() override;
	void Update() override;

	void OnCollisionEnter(shared_ptr<GameObject> other) override;

	void OnDestroy() override;

	void LoadXML(Bulb::XMLElement compElem) override;
	void SaveXML(Bulb::XMLElement compElem) override;

public:
	void TakeDamage(int damage) override;

	void HitDelay() override;

	int GetCurrentHealth() { return _health; }

private:
	void SetState(BossState state) {
		if (_currentState == state) return;
		_currentState = state;
		_patterns[static_cast<int>(_currentState)]->StateStart(this);
	}

	void SetDamageText(int damage);
	void UpdateDamageText();

	void AnimationEventListener(AnimationEvent event) override;

public:
	bool blockExecute = true;

private:
	shared_ptr<Rigidbody> _hitbox;
	shared_ptr<Rigidbody> _axeRb;

	BossState _currentState = BossState::IDLE;
	bool _isStateChanged = false;

	vector<BaseState<BossScript>*> _patterns;
	Bulb::Vector3 _targetVec;
	float _targetDistance;

	shared_ptr<UIElement> _enemyStateUI;
	shared_ptr<UIText> _damageText;
	shared_ptr<UISlider> _healthBarUI;
	float _damageTextTime = 0.0f;
	int _cumulativeDamage = 0;

	bool _rotateToTarget = false;

	shared_ptr<AudioSource> _footAs;
	shared_ptr<AudioSource> _bodyAs;
	shared_ptr<AudioSource> _axeAs;

	shared_ptr<AudioClip> _footstepSounds[5];
	shared_ptr<AudioClip> _hitSound;
	shared_ptr<AudioClip> _axeSound;
};
