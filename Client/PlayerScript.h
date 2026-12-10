#pragma once
#include "EntityBase.h"
#include "BaseState.h"
#include "CommonStructs.h"

class TPVCamera;
class Interactable;

enum class PlayerState {
	IDLE,
	WALK,
	RUN,
	ATTACKCOMBO1,
	ATTACKCOMBO2,
	ATTACKCOMBO3,
	ROLL,
	STRAFE_FORWARD,
	STRAFE_BACK,
	STRAFE_RIGHT,
	STRAFE_LEFT,
	INTERACT,
	ENTER_VEIL
};

enum class PlayerMoveDir {
	NONE,
	FORWARD,
	BACKWARD,
	RIGHT,
	LEFT
};

class PlayerScript : public EntityBase
{
#pragma region Player State Class
	class IdleState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class WalkState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class RunState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class AttackCombo1State : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class AttackCombo2State : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class AttackCombo3State : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class RollState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	private:
		Bulb::Vector3 _rollDir;
	};

	class StrafeForwardState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class StrafeBackState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class StrafeRightState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class StrafeLeftState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class InteractState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};

	class EnterVeilState : public BaseState<PlayerScript> {
	public:
		void StateStart(PlayerScript* owner) override;
		void StateUpdate(PlayerScript* owner) override;
	};
#pragma endregion

public:
	~PlayerScript();

	void Init() override;
	void Update() override;

	void OnCollisionEnter(shared_ptr<GameObject> other) override;

	void OnCollisionExit(shared_ptr<GameObject> other) override;

	void OnDestroy() override;

	void LoadXML(Bulb::XMLElement compElem) override;
	void SaveXML(Bulb::XMLElement compElem) override;

public:
	bool Roll();
	bool Attack();
	bool Move();
	void LockOn();
	void LockRelease();

	void SetState(PlayerState state, bool forced = false) {
		if (_playerMovementState == state && !forced) return;
		_playerMovementState = state;
		_states[static_cast<int>(_playerMovementState)]->StateStart(this);
	}

	void HitDelay() override;

private:
	void UpdateMoveDir();

	void Interact();

	void RecoveryStemina();

	void TakeDamage(int damage);

	// Decrease stemina per second
	void DecreaseStemina(float value, bool instantChange = true);

	void AnimationVelocityUpdate();

	void AnimationEventListener(AnimationEvent event) override;

public:
	shared_ptr<TPVCamera> tpvCameraScript;

private:
	shared_ptr<Rigidbody> _swordRb;
	shared_ptr<AudioSource> _swordAs;

	shared_ptr<UISlider> _hpBar;
	shared_ptr<UISlider> _steminaBar;
	shared_ptr<UIPanel> _interactInfoPanel;
	shared_ptr<UIText> _interactInfoText;

	float _steminaMax = 60.0f;
	float _stemina = 60.0f;
	float _steminaRecoveryValue = 10.0f;

	float _runSteminaValue = 5.0f;		// Per Tick
	float _evadeSteminaValue = 10.0f;
	float _attackSteminaValue = 8.0f;

	float _speed = 1.55f;
	float _rotationSpeed = 17.0f;
	Bulb::Vector3 _animEventVel = { 0.0f, 0.0f, 0.0f };

	PlayerState _playerMovementState = PlayerState::IDLE;
	PlayerMoveDir _playerMoveDirection = PlayerMoveDir::NONE;

	shared_ptr<GameObject> _lockOnTarget;
	bool _isLockOn = false;
	float _targetDistance = 0.0f;

	Bulb::Vector3 _movingDirection;

	vector<BaseState<PlayerScript>*> _states;

	float _recoverySteminaDelayedTime = 0.0f;
	bool _isRecoveryPossible = true;

	bool _isEvading = false;

	vector<shared_ptr<Interactable>> _interactableScripts;

	shared_ptr<AudioClip> _playerFootstepSounds[5];
	shared_ptr<AudioClip> _playerGetHitSound[2];
	shared_ptr<AudioClip> _playerGetHitMassiveSound;
	shared_ptr<AudioClip> _hitSound;

	shared_ptr<AudioSource> _playerFootAs;
	shared_ptr<AudioSource> _hitAs;
};
