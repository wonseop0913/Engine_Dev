#include "pch.h"
#include "PlayerScript.h"
#include "TPVCamera.h"
#include "BossScript.h"
#include "ZombieScript.h"
#include "Interactable.h"
#include "MainSceneScript.h"
#include "CommonStructs.h"
#include "Managers.h"

using namespace Bulb;

REGISTER_COMPONENT(PlayerScript)

PlayerScript::~PlayerScript()
{

}

void PlayerScript::Init()
{
	_gameObject = GetGameObject();

	_transform = _gameObject->GetTransform();
	_centerTransform = _transform->GetChild("mixamorig:Spine1").get();

	auto swordObj = _transform->GetChild("mixamorig:Sword_joint")->GetGameObject();
	swordObj->SetTag("AttackAlly");

	_swordRb = static_pointer_cast<Rigidbody>(ComponentFactory::Create("Rigidbody"));
	_swordRb->SetStatic(true);
	_swordRb->SetGravity(false);
	_swordRb->SetColliderTrigger(true);
	_swordRb->SetColliderExtents({ 0.035f, 0.02f, 0.37f });
	_swordRb->SetColliderOffset({ 0.0f, 0.0f, -0.46f });
	_swordRb->SetColliderRotationOffset({ -4.0f, 15.0f, 0.0f });
	_swordRb->SetPhysicsActive(false);
	swordObj->AddComponent(_swordRb);

	_swordAs = swordObj->GetComponent<AudioSource>();

	_animator = _gameObject->GetComponent<Animator>();
	_animator->LoadAnimationEvents("..\\Resources\\Animations\\Paladin WProp J Nordstrom\\AnimationEvents.xml");
	_animator->animationEvent += [this](AnimationEvent e) {
		this->AnimationEventListener(e);
	};

	_movingDirection = { 0.0f, 0.0f, 0.0f };

	_controller = _gameObject->GetComponent<CharacterController>();
	_controller->SetHalfHeight(0.5f);
	_controller->SetRadius(0.3f);
	_controller->SetOffset(Vector3(0.0f, 0.8f, 0.0f));

	// UI
	{
		_hpBar = Bulb::UIManager::CreateUI<UISlider>();
		_hpBar->SetHandleActive(false);
		_hpBar->SetInteractable(false);
		_hpBar->GetTransform()->SetPivot({ 0.0f, 1.0f });
		_hpBar->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
		_hpBar->GetTransform()->SetLocalPosition({ 15.0f, -15.0f, 0.0f });
		_hpBar->SetEntireSize({ _health * 5.0f, 15.0f });
		_hpBar->SetFillColor({ 1.0f, 0.0f, 0.0f, 1.0f });
		_hpBar->SetValueMaxLimit(100.0f);
		_hpBar->SetValue(100.0f);

		_steminaBar = Bulb::UIManager::CreateUI<UISlider>();
		_steminaBar->SetHandleActive(false);
		_steminaBar->SetInteractable(false);
		_steminaBar->GetTransform()->SetPivot({ 0.0f, 1.0f });
		_steminaBar->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
		_steminaBar->GetTransform()->SetLocalPosition({ 15.0f, -35.0f, 0.0f });
		_steminaBar->SetEntireSize({ _steminaMax * 5.0f, 15.0f });
		_steminaBar->SetFillColor({ 0.0f, 1.0f, 0.0f, 1.0f });
		_steminaBar->SetValueMaxLimit(_steminaMax);
		_steminaBar->SetValue(_stemina);

		_interactInfoPanel = Bulb::UIManager::CreateUI<UIPanel>();
		_interactInfoPanel->GetTransform()->SetPivot({ 0.5f, 0.0f });
		_interactInfoPanel->GetTransform()->SetPosition({ 0.0f, -400.0f, 0.0f });
		_interactInfoPanel->GetTransform()->SetSize({ 500.0f, 50.0f });
		_interactInfoPanel->SetColor({ 0.0f, 0.0f, 0.0f, 0.1f });
		_interactInfoPanel->SetActive(false);

		_interactInfoText = Bulb::UIManager::CreateUI<UIText>();
		_interactInfoText->GetTransform()->SetSize({ 500.0f, 50.0f });
		_interactInfoText->SetFont(L"KoPubBatang");
		_interactInfoText->SetText(L"E키를 눌러 상호작용");
		_interactInfoText->SetFontSize(22);
		_interactInfoText->SetActive(false);
		_interactInfoText->GetTransform()->SetParent(_interactInfoPanel->GetTransform());
	}

	tpvCameraScript = Bulb::SceneManager::GetObject("TPVCamera")->GetComponent<TPVCamera>();

	_states.push_back(new IdleState());
	_states.push_back(new WalkState());
	_states.push_back(new RunState());
	_states.push_back(new AttackCombo1State());
	_states.push_back(new AttackCombo2State());
	_states.push_back(new AttackCombo3State());
	_states.push_back(new RollState());
	_states.push_back(new StrafeForwardState());
	_states.push_back(new StrafeBackState());
	_states.push_back(new StrafeRightState());
	_states.push_back(new StrafeLeftState());
	_states.push_back(new InteractState());
	_states.push_back(new EnterVeilState());

	SetState(PlayerState::IDLE, true);

	_playerFootstepSounds[0] = Bulb::SoundManager::LoadSound("Sounds/PlayerStep1.wav", false);
	_playerFootstepSounds[1] = Bulb::SoundManager::LoadSound("Sounds/PlayerStep2.wav", false);
	_playerFootstepSounds[2] = Bulb::SoundManager::LoadSound("Sounds/PlayerStep3.wav", false);
	_playerFootstepSounds[3] = Bulb::SoundManager::LoadSound("Sounds/PlayerStep4.wav", false);
	_playerFootstepSounds[4] = Bulb::SoundManager::LoadSound("Sounds/PlayerStep5.wav", false);

	_playerGetHitSound[0] = Bulb::SoundManager::LoadSound("Sounds/PlayerGetHit1.wav", false);
	_playerGetHitSound[1] = Bulb::SoundManager::LoadSound("Sounds/PlayerGetHit2.wav", false);

	_playerGetHitMassiveSound = Bulb::SoundManager::LoadSound("Sounds/PlayerGetHitMassive1.wav", false);

	_hitSound = Bulb::SoundManager::LoadSound("Sounds/AxeHit.wav", false);

	_playerFootAs = _gameObject->GetComponent<AudioSource>();
	_hitAs = _transform->GetChild("mixamorig:Hips")->GetGameObject()->GetComponent<AudioSource>();

	_hitAs->SetSound(_playerGetHitSound[0]);
}

void PlayerScript::Update()
{
	if (auto* target = GameObject::Resolve(_lockOnTarget)) {
		if (target->GetTag() == "EnemyDeath")
			LockRelease();
		else
			_targetDistance = (_transform->GetPosition() - target->GetTransform()->GetPosition()).Length();
	}
	else {
		_targetDistance = FLT_MAX;
		if (_isLockOn) LockRelease();
	}

	if (Bulb::InputManager::IsKeyDown(KeyValue::Q))
		LockOn();

	RecoveryStemina();

	if (_isOnHitDelay) {
		_hitDelayTime -= TIME->DeltaTime();
		if (_hitDelayTime <= 0.0f) {
			_hitDelayTime = 0.0f;
			_animator->PlayAnimation();
			_isOnHitDelay = false;
		}
	}

	// Interact
	Interact();

	UpdateMoveDir();

	_states[static_cast<int>(_playerMovementState)]->StateUpdate(this);
}

void PlayerScript::OnCollisionEnter(shared_ptr<GameObject> other)
{
	if (other->GetTag() == "AttackHostile")
	{
		if (_health > 0 && !_isEvading) {
			AttackInfo* attackInfo = (AttackInfo*)(other->GetComponent<Rigidbody>()->customData);
			TakeDamage(attackInfo->damage);
			_hitAs->Play();
			if (auto* attacker = GameObject::Resolve(attackInfo->attakee))
				if (auto* boss = attacker->GetComponent<BossScript>()) boss->HitDelay();
		}
	}

	if (other->GetTag() == "Interactable") {
		_interactableObjects.push_back(other->GetHandle());
	}
}

void PlayerScript::OnCollisionExit(shared_ptr<GameObject> other)
{
	if (other->GetTag() == "Interactable") {
		_interactableObjects.erase(remove(_interactableObjects.begin(), _interactableObjects.end(),
			other->GetHandle()), _interactableObjects.end());
	}
}

void PlayerScript::OnDestroy()
{
	cout << "OnDestroy - PlayerScript:" << _id << "\n";

	tpvCameraScript = nullptr;

	_gameObject = nullptr;
	_transform = nullptr;
	_animator = nullptr;
	_controller = nullptr;
	_swordRb.reset();
	_swordAs = nullptr;

	_hpBar.reset();
	_steminaBar.reset();
	_interactInfoPanel.reset();
	_interactInfoText.reset();

	_lockOnTarget = {};

	for (auto& state : _states) {
		delete state;
	}

	_interactableObjects.clear();

	_playerFootAs = nullptr;
	_hitAs = nullptr;
}

void PlayerScript::LoadXML(Bulb::XMLElement compElem)
{

}

void PlayerScript::SaveXML(Bulb::XMLElement compElem)
{
	compElem.SetAttribute("ComponentType", "PlayerScript");
}

bool PlayerScript::Roll()
{
	if (Managers::Ui.IsAnyUIActive()) return false;

	if (Bulb::InputManager::IsKeyDown(KeyValue::SPACE)) {
		SetState(PlayerState::ROLL);
		return true;
	}

	return false;
}

bool PlayerScript::Attack()
{
	if (Managers::Ui.IsAnyUIActive()) return false;

	if (Bulb::InputManager::IsMouseLeftButtonDown() &&
		_stemina >= _attackSteminaValue) {
		SetState(PlayerState::ATTACKCOMBO1);
		return true;
	}

	return false;
}

bool PlayerScript::Move()
{
	if (!_controller->IsOnGround()) return false;

	if (_movingDirection.Length() == 0.0f) {
		SetState(PlayerState::IDLE);
		return false;
	}

	Bulb::Vector3 interpolatedDir = MathHelper::InterpolateVector(_transform->GetBack(), _movingDirection, _rotationSpeed);

	if ((Bulb::InputManager::IsKeyDown(KeyValue::SHIFT) || _playerMovementState == PlayerState::RUN) &&
		_stemina > 0.0f) {
		_movingDirection = interpolatedDir;
		SetState(PlayerState::RUN);
	}
	else {
		if (GameObject::Resolve(_lockOnTarget)) {
			switch (_playerMoveDirection) {
				case PlayerMoveDir::RIGHT:
					SetState(PlayerState::STRAFE_RIGHT);
					break;
				case PlayerMoveDir::LEFT:
					SetState(PlayerState::STRAFE_LEFT);
					break;
				case PlayerMoveDir::FORWARD:
					SetState(PlayerState::STRAFE_FORWARD);
					break;
				case PlayerMoveDir::BACKWARD:
					SetState(PlayerState::STRAFE_BACK);
					break;
			}
		}
		else {
			_movingDirection = interpolatedDir;
			SetState(PlayerState::WALK);
		}
	}

	return true;
}

void PlayerScript::LockOn()
{
	if (_isLockOn) {
		LockRelease();
		return;
	}

	vector<shared_ptr<GameObject>> enemies = Bulb::PhysicsManager::OverlapSphere(_transform->GetPosition(), 20.0f, "Enemy"); float minDistance = FLT_MAX;
	shared_ptr<GameObject> bestTarget = nullptr;

	Vector3 camPos = Camera::GetCurrentCamera()->GetTransform()->GetPosition();
	Vector3 camLook = Camera::GetCurrentCamera()->GetTransform()->GetLook();

	for (auto& enemy : enemies) {
		Vector3 enemyPos = enemy->GetComponent<EntityBase>()->GetCenterTransform()->GetPosition();
		Vector3 dirToEnemy = (enemyPos - camPos).Normalize();
		float distance = (enemyPos - camPos).Length();

		// 시야각 체크 (내적)
		float dot = camLook.Dot(dirToEnemy);
		if (dot < 0.5f) continue; // 실제 사용중인 pov값 받아오도록 바꿔야함.

		// 레이캐스트 장애물 체크
		Bulb::RayCastResult hitResult = Bulb::PhysicsManager::RayCast(camPos, dirToEnemy, distance);
		if (hitResult.HitFlag)
			continue;

		// 가장 가까운 거리 비교
		float dist = (_transform->GetPosition() - enemyPos).Length();
		if (dist < minDistance) {
			minDistance = dist;
			bestTarget = enemy;
		}
	}

	if (bestTarget) {
		_lockOnTarget = bestTarget->GetHandle();
		_isLockOn = true;

		if (tpvCameraScript == nullptr)
			Bulb::DebugManager::ErrorLog("Can't Find TPVCamera Component!");
		else {
			tpvCameraScript->isLockOn = true;
			tpvCameraScript->lockOnTarget = _lockOnTarget;
		}
	}
}

void PlayerScript::LockRelease()
{
	_isLockOn = false;
	_lockOnTarget = {};

	if (tpvCameraScript == nullptr)
		Bulb::DebugManager::ErrorLog("Can't Find TPVCamera Component!");
	else {
		tpvCameraScript->isLockOn = false;
		tpvCameraScript->lockOnTarget = {};
	}
}

void PlayerScript::HitDelay()
{
	_isOnHitDelay = true;
	_hitDelayTime = 0.08f;
	_animator->PauseAnimation();
}

void PlayerScript::UpdateMoveDir()
{
	if (Managers::Ui.IsAnyUIActive()) {
		_movingDirection = { 0.0f, 0.0f, 0.0f };
		return;
	}

	int moveZ = (Bulb::InputManager::IsKeyPress(KeyValue::W) ? 1 : 0) - (Bulb::InputManager::IsKeyPress(KeyValue::S) ? 1 : 0);
	int moveX = (Bulb::InputManager::IsKeyPress(KeyValue::D) ? 1 : 0) - (Bulb::InputManager::IsKeyPress(KeyValue::A) ? 1 : 0);

	if (moveX == 1)
		_playerMoveDirection = PlayerMoveDir::RIGHT;
	else if (moveX == -1)
		_playerMoveDirection = PlayerMoveDir::LEFT;
	else if (moveZ == 1)
		_playerMoveDirection = PlayerMoveDir::FORWARD;
	else if (moveZ == -1)
		_playerMoveDirection = PlayerMoveDir::BACKWARD;

	auto* cameraTransform = Camera::GetCurrentCamera()->GetTransform();
	Vector3 look = cameraTransform->GetLook();
	Vector3 right = cameraTransform->GetRight();
	look.y = 0.0f;
	right.y = 0.0f;

	_movingDirection = (look * moveZ + right * moveX).Normalize();
}

void PlayerScript::Interact()
{
	// 1. 상호작용 비활성화 객체 삭제
	// 2. 삭제 후 상호작용 검증
	// + 따라서 원래 비활성화 상태였던 객체가 활성화 상태로 바뀐 경우 상호작용을 하려면 다시 CollisionEnter가 작동해야함
	_interactableObjects.erase(remove_if(_interactableObjects.begin(), _interactableObjects.end(),
		[](GameObjectHandle handle) {
			auto* obj = GameObject::Resolve(handle);
			auto* script = obj ? obj->GetComponent<Interactable>() : nullptr;
			return script == nullptr || !script->isInteractable;
		}), _interactableObjects.end());

	if (!_interactableObjects.empty() && !Managers::Ui.IsAnyUIActive()) {
		if (!_interactInfoPanel->IsActive())
			_interactInfoPanel->SetActive(true);
		if (Bulb::InputManager::IsKeyDown(KeyValue::E) &&
			!_animator->IsTransitionBlocked()) {
			if (auto* obj = GameObject::Resolve(_interactableObjects[0]))
				if (auto* script = obj->GetComponent<Interactable>())
					script->Interact(_gameObject->shared_from_this());
		}
	}
	else {
		if (_interactInfoPanel->IsActive())
			_interactInfoPanel->SetActive(false);
	}
}

void PlayerScript::RecoveryStemina()
{
	if (!_isRecoveryPossible)
		_recoverySteminaDelayedTime -= TIME->DeltaTime();
	else if (_stemina < _steminaMax) {
		_stemina += _steminaRecoveryValue * TIME->DeltaTime();
		if (_stemina > _steminaMax) _stemina = _steminaMax;
	}

	if (_recoverySteminaDelayedTime < 0.0f) {
		_recoverySteminaDelayedTime = 0.0f;
		_isRecoveryPossible = true;
	}

	_steminaBar->SetValue(_stemina);
}

void PlayerScript::TakeDamage(int damage)
{
	_health -= damage;
	_hpBar->SetValue(_health);
}

void PlayerScript::DecreaseStemina(float value, bool instantChange)
{
	if (instantChange) {
		_stemina -= value;
	}
	else {
		_stemina -= value * TIME->DeltaTime();
	}

	if (_stemina < 0.0f) _stemina = 0.0f;

	_recoverySteminaDelayedTime = 1.0f;
	_isRecoveryPossible = false;
}

void PlayerScript::AnimationVelocityUpdate()
{
	if (_animEventVel.Length() > 0.0f) {
		if (_targetDistance > 1.3f)
			_transform->Translate(_animEventVel * TIME->DeltaTime());
	}
}

void PlayerScript::AnimationEventListener(AnimationEvent event)
{
	if (event.customEventName == "Attack") {
		bool attackFlag = event.datas[2].x == 1;

		_swordRb->SetPhysicsActive(attackFlag);
		if (attackFlag) {
			_attackInfo.attakee = _gameObject->GetHandle();
			_attackInfo.damage = event.datas[0].w;
			_swordRb->customData = &_attackInfo;
			DecreaseStemina(_attackSteminaValue, true);
		}
	}
	else if (event.customEventName == "Sound") {
		if (event.strData == "PlayerAttack")
			_swordAs->Play();
	}
	else if (event.customEventName == "Step") {
		_playerFootAs->SetSound(_playerFootstepSounds[Utils::Random(0, 4)]);
		_playerFootAs->Play();
	}
	else if (event.customEventName == "Evade") {
		_isEvading = event.datas[0].x == 1;
	}
	else if (event.customEventName == "Velocity") {
		// _transform->GetBack() * event.datas[0].x + _transform->GetUp() * event.datas[0].y + _transform->GetLeft() * event.datas[0].z;
		_animEventVel = _transform->GetBack() * event.datas[0].x + _transform->GetUp() * event.datas[0].y + _transform->GetLeft() * event.datas[0].z;
	}
}

void PlayerScript::IdleState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("idle_sword_4");
	owner->_animator->SetLoop(true);
}

void PlayerScript::IdleState::StateUpdate(PlayerScript* owner)
{
	if (owner->Attack()) return;
	if (owner->Move()) return;

	if (auto* target = GameObject::Resolve(owner->_lockOnTarget)) {
		owner->_transform->LookAtWithNoRoll(
			owner->_transform->GetPosition() -
			MathHelper::InterpolateVector(
				owner->_transform->GetBack(),
				target->GetTransform()->GetPosition() - owner->_transform->GetPosition(),
				owner->_rotationSpeed
			)
		);
	}
}

void PlayerScript::WalkState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("walk_sword_forward");
	owner->_animator->SetLoop(true);
}

void PlayerScript::WalkState::StateUpdate(PlayerScript* owner)
{
	if (!owner->_controller->IsOnGround()) {
		owner->SetState(PlayerState::IDLE);
		return;
	}

	if (owner->Roll()) return;
	if (owner->Attack()) return;
	if (!owner->Move()) return;

	owner->_transform->LookAtWithNoRoll(owner->_transform->GetPosition() - owner->_movingDirection);
	owner->_controller->SetVelocity(owner->_movingDirection * owner->_speed);
}

void PlayerScript::RunState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("run_sword_forward");
	owner->_animator->SetLoop(true);
}

void PlayerScript::RunState::StateUpdate(PlayerScript* owner)
{
	if (!owner->_controller->IsOnGround()) {
		owner->SetState(PlayerState::IDLE);
		return;
	}

	if (owner->Roll()) return;
	if (owner->Attack()) return;
	if (!owner->Move()) return;

	owner->_transform->LookAtWithNoRoll(owner->_transform->GetPosition() - owner->_movingDirection);
	owner->_controller->SetVelocity(owner->_movingDirection * owner->_speed * 3.0f);

	owner->DecreaseStemina(owner->_runSteminaValue, false);
}

void PlayerScript::AttackCombo1State::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("sword_combo1");
	owner->_animator->SetLoop(false);
	owner->_animator->SetTransitionBlock(true);
}

void PlayerScript::AttackCombo1State::StateUpdate(PlayerScript* owner)
{
	if (!owner->_animator->IsTransitionBlocked()) {
		if (owner->Roll()) return;

		if (Bulb::InputManager::IsMouseLeftButtonDown() &&
			owner->_stemina >= owner->_attackSteminaValue) {
			owner->SetState(PlayerState::ATTACKCOMBO2);
			return;
		}
	}

	owner->AnimationVelocityUpdate();

	if (owner->_animator->IsCurrentAnimationEnd() && !owner->_animator->IsInTransition()) {
		owner->_animEventVel = { 0.0f, 0.0f, 0.0f };
		owner->SetState(PlayerState::IDLE);
	}
}

void PlayerScript::AttackCombo2State::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("sword_combo2");
	owner->_animator->SetLoop(false);
	owner->_animator->SetTransitionBlock(true);
}

void PlayerScript::AttackCombo2State::StateUpdate(PlayerScript* owner)
{
	if (!owner->_animator->IsTransitionBlocked()) {
		if (owner->Roll()) return;

		if (Bulb::InputManager::IsMouseLeftButtonDown() &&
			owner->_stemina >= owner->_attackSteminaValue) {
			owner->SetState(PlayerState::ATTACKCOMBO3);
			return;
		}
	}

	owner->AnimationVelocityUpdate();

	if (owner->_animator->IsCurrentAnimationEnd() && !owner->_animator->IsInTransition()) {
		owner->_animEventVel = { 0.0f, 0.0f, 0.0f };
		owner->SetState(PlayerState::IDLE);
	}
}

void PlayerScript::AttackCombo3State::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("sword_combo3");
	owner->_animator->SetLoop(false);
	owner->_animator->SetTransitionBlock(true);
}

void PlayerScript::AttackCombo3State::StateUpdate(PlayerScript* owner)
{
	if (!owner->_animator->IsTransitionBlocked()) {
		if (owner->Roll()) return;
	}

	owner->AnimationVelocityUpdate();

	if (owner->_animator->IsCurrentAnimationEnd() && !owner->_animator->IsInTransition()) {
		owner->_animEventVel = { 0.0f, 0.0f, 0.0f };
		owner->SetState(PlayerState::IDLE);
	}
}

void PlayerScript::RollState::StateStart(PlayerScript* owner)
{
  	owner->_animator->SetCurrentAnimation("roll");
 	owner->_animator->SetLoop(false);

	owner->DecreaseStemina(owner->_evadeSteminaValue, true);
	_rollDir = owner->_movingDirection;
	owner->_transform->LookAtWithNoRoll(owner->_transform->GetPosition() - _rollDir);
}

void PlayerScript::RollState::StateUpdate(PlayerScript* owner)
{
	// owner->_transform->LookAtWithNoRoll(owner->_transform->GetPosition() - _rollDir);

	owner->AnimationVelocityUpdate();

	// 다른 애니메이션의 종말점 근처에서 구르기를 사용하는 경우
	// Evade 이벤트가 true로 호출되고 완전히 전환되기 전에 현재 애니메이션이 끝나면
	// 구르기 애니메이션도 같이 끝나서 false값의 Evade 이벤트가 호출되지 않음.
	// 엔진 단에서 해결해야될수도
	if (!owner->_animator->IsInTransition() && owner->_animator->IsCurrentAnimationEnd()) {
		owner->_animEventVel = { 0.0f, 0.0f, 0.0f };
 		owner->SetState(PlayerState::IDLE);
	}
}

void PlayerScript::StrafeForwardState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("walk_sword_forward");
	owner->_animator->SetLoop(true);
}

void PlayerScript::StrafeForwardState::StateUpdate(PlayerScript* owner)
{
	if (owner->Roll()) return;
	if (owner->Attack()) return;
	if (!owner->Move()) return;

	auto* target = GameObject::Resolve(owner->_lockOnTarget);
	if (target == nullptr) return;
	Vector3 targetPos = target->GetTransform()->GetPosition();
	Vector3 playerPos = owner->_transform->GetPosition();
	targetPos.y = playerPos.y;

	owner->_transform->LookAtWithNoRoll(
		playerPos -
		MathHelper::InterpolateVector(
			owner->_transform->GetBack(),
			targetPos - playerPos,
			owner->_rotationSpeed
		)
	);
	owner->_controller->SetVelocity(owner->_movingDirection * owner->_speed);
}

void PlayerScript::StrafeBackState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("walk_sword_back");
	owner->_animator->SetLoop(true);
}

void PlayerScript::StrafeBackState::StateUpdate(PlayerScript* owner)
{
	if (owner->Roll()) return;
	if (owner->Attack()) return;
	if (!owner->Move()) return;

	auto* target = GameObject::Resolve(owner->_lockOnTarget);
	if (target == nullptr) return;
	Vector3 targetPos = target->GetTransform()->GetPosition();
	Vector3 playerPos = owner->_transform->GetPosition();
	targetPos.y = playerPos.y;

	owner->_transform->LookAtWithNoRoll(
		playerPos -
		MathHelper::InterpolateVector(
			owner->_transform->GetBack(),
			targetPos - playerPos,
			owner->_rotationSpeed
		)
	);
	owner->_controller->SetVelocity(owner->_movingDirection * owner->_speed * 0.8f);
}

void PlayerScript::StrafeRightState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("strafe_sword_right");
	owner->_animator->SetLoop(true);
}

void PlayerScript::StrafeRightState::StateUpdate(PlayerScript* owner)
{
	if (owner->Roll()) return;
	if (owner->Attack()) return;
	if (!owner->Move()) return;

	auto* target = GameObject::Resolve(owner->_lockOnTarget);
	if (target == nullptr) return;
	Vector3 targetPos = target->GetTransform()->GetPosition();
	Vector3 playerPos = owner->_transform->GetPosition();
	targetPos.y = playerPos.y;

	owner->_transform->LookAtWithNoRoll(
		playerPos -
		MathHelper::InterpolateVector(
			owner->_transform->GetBack(),
			targetPos - playerPos,
			owner->_rotationSpeed
		)
	);
	owner->_controller->SetVelocity(owner->_movingDirection * owner->_speed * 0.8f);
}

void PlayerScript::StrafeLeftState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("strafe_sword_left");
	owner->_animator->SetLoop(true);
}

void PlayerScript::StrafeLeftState::StateUpdate(PlayerScript* owner)
{
	if (owner->Roll()) return;
	if (owner->Attack()) return;
	if (!owner->Move()) return;

	auto* target = GameObject::Resolve(owner->_lockOnTarget);
	if (target == nullptr) return;
	Vector3 targetPos = target->GetTransform()->GetPosition();
	Vector3 playerPos = owner->_transform->GetPosition();
	targetPos.y = playerPos.y;

	owner->_transform->LookAtWithNoRoll(
		playerPos -
		MathHelper::InterpolateVector(
			owner->_transform->GetBack(),
			targetPos - playerPos,
			owner->_rotationSpeed
		)
	);
	owner->_controller->SetVelocity(owner->_movingDirection * owner->_speed * 0.8f);
}

void PlayerScript::InteractState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("casting_sword");
	owner->_animator->SetLoop(false);
}

void PlayerScript::InteractState::StateUpdate(PlayerScript* owner)
{
	if (owner->_animator->IsCurrentAnimationEnd()) {
		owner->SetState(PlayerState::IDLE);
	}
}

void PlayerScript::EnterVeilState::StateStart(PlayerScript* owner)
{
	owner->_animator->SetCurrentAnimation("walk_sword_forward");
	owner->_animator->SetLoop(true);

	owner->_controller->SetGravity(false);
	owner->_controller->SetPhysicsActive(false);

	owner->_transform->LookAtWithNoRoll(owner->_transform->GetPosition() - Bulb::Vector3(1.0f, 0.0f, 0.0f));
}

void PlayerScript::EnterVeilState::StateUpdate(PlayerScript* owner)
{
	if (owner->_transform->GetPosition().x < 23.5f) {
		owner->_transform->Translate(Bulb::Vector3(1.0f, 0.0f, 0.0f) * owner->_speed * 0.8f * TIME->DeltaTime());
	}
	else {
		owner->SetState(PlayerState::IDLE);
		owner->_controller->SetGravity(true);
		owner->_controller->SetPhysicsActive(true);
		Bulb::SceneManager::GetObject("SceneScript")->GetComponent<MainSceneScript>()->SetState(MainSceneState::BossFight);
	}
}
