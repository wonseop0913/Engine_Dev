#include "pch.h"
#include "TPVCamera.h"
#include "EntityBase.h"
#include "Managers.h"

using namespace Bulb;

REGISTER_COMPONENT(TPVCamera)

TPVCamera::~TPVCamera()
{

}

void TPVCamera::Init()
{
	GetGameObject()->SetTag("TPVCamera");

	_transform = GetTransform();

	cameraTransform = _transform->GetChild(_cameraTransformName);
	armTransform = _transform->GetChild(_armTransformName);

	if (cameraTransform == nullptr) {
		Bulb::DebugManager::ErrorLog("Camera Transform was nullptr!");
		return;
	}
	if (armTransform == nullptr) {
		Bulb::DebugManager::ErrorLog("Camera arm Transform was nullptr!");
		return;
	}

	armTransform->SetLocalPosition(Vector3(0.0f, 0.0f, 0.0f));
	cameraTransform->SetLocalPosition(Vector3(0.0f, 0.0f, -distance));

	if (!GameObject::Resolve(ownerObject)) {
		shared_ptr<GameObject> go = Bulb::SceneManager::GetObjectWithTag(initTargetTag);
		if (go != nullptr) ownerObject = go->GetHandle();
		else Bulb::DebugManager::ErrorLog("Owner with tag named " + initTargetTag + " was not found.");
	}

	if (auto* owner = GameObject::Resolve(ownerObject)) {
		auto* onwerTransform = owner->GetTransform();
		_pivotPosition = onwerTransform->GetPosition() + offset;
		_transform->SetPosition(_pivotPosition);
		cameraTransform->LookAtWithNoRoll(_pivotPosition);
	}

	if (rotationSharpness < 0.1f || rotationSharpness > 1.0f) {
		Bulb::DebugManager::WarnLog("[TPVCamera] - Rotation sharpness value should be between 0.1 to 1.0! Value has been clamped automatically.");
		rotationSharpness = clamp(rotationSharpness, 0.1f, 1.0f);
	}

	if (pivotMovementSharpness < 1.0f || pivotMovementSharpness > 10.0f) {
		Bulb::DebugManager::WarnLog("[TPVCamera] - Pivot movement sharpness value should be between 1.0 to 10.0! Value has been clamped automatically.");
		pivotMovementSharpness = clamp(pivotMovementSharpness, 1.0f, 10.0f);
	}

	_lockOnMarker = Bulb::UIManager::CreateUI<UIPanel>();
	_lockOnMarker->GetTransform()->SetDynamicPosition(true);
	_lockOnMarker->GetTransform()->SetSize(Vector2(60.0f, 60.0f));
	_lockOnMarker->SetTexture(L"..\\Resources\\Textures\\LockOnMarker.png");
	_lockOnMarker->SetActive(false);

}

void TPVCamera::Update()
{
	// DEBUG
	if (Bulb::InputManager::IsKeyDown(KeyValue::NUM_1)) {
		Bulb::InputManager::SetMouseCenterFixMode(!Bulb::InputManager::IsMouseCenterFixed());
		ShowCursor(Bulb::InputManager::IsMouseCenterFixed() ? FALSE : TRUE);
	}

	auto* owner = GameObject::Resolve(ownerObject);
	if (owner == nullptr) {
		if (_lockOnMarker && _lockOnMarker->IsActive()) _lockOnMarker->SetActive(false);
		return;
	}
	if (!isCameraControllOn || cameraTransform == nullptr)
		return;

	auto* onwerTransform = owner->GetTransform();
	if (owner->GetFramesDirty() > 0) {
		_targetPivotPosition = onwerTransform->GetPosition() + offset;
	}

	// targetPivotPosition -> actual dest
	// pivotPosition -> lerp dest
	if ((_targetPivotPosition - _pivotPosition).Length() > 0.000001f) {
		_pivotPosition = _pivotPosition + (_targetPivotPosition - _pivotPosition) * pivotMovementSharpness * TIME->DeltaTime();
		_transform->SetPosition(_pivotPosition);
	}

	Bulb::RayCastResult rayCastResult = Bulb::PhysicsManager::RayCast(_pivotPosition, cameraTransform->GetPosition() - _pivotPosition, distance + 0.2f);
	if (rayCastResult.HitFlag) cameraTransform->SetLocalPosition({ 0.0f, 0.0f, -max(rayCastResult.Distance - 0.2f, 0.5f)});
	else cameraTransform->SetLocalPosition({ 0.0f, 0.0f, -distance });

	if (!Managers::Ui.IsAnyUIActive()) {
		if (!isLockOn) {
			float deltaX = Bulb::InputManager::GetMouseDeltaNormalized().x * sensitivity;
			float deltaY = Bulb::InputManager::GetMouseDeltaNormalized().y * sensitivity;

			if (_lockOnMarker->IsActive())
				_lockOnMarker->SetActive(false);

			if (abs(deltaX) > 0.0f)
				_transform->Rotate(Vector3(0.0f, deltaX, 0.0f));
			if (abs(deltaY) > 0.0f) {
				_pitch += deltaY * 50.0f;
				_pitch = clamp(_pitch, pitchLimit.y, pitchLimit.x);
				armTransform->SetLocalRotation(Vector3(_pitch, 0.0f, 0.0f));
			}
		}
		else if (auto* target = GameObject::Resolve(lockOnTarget)) {
			auto* entity = target->GetComponent<EntityBase>();
			auto* lockOnTargetTransform = entity ? entity->GetCenterTransform() : nullptr;
			if (lockOnTargetTransform == nullptr) {
				if (_lockOnMarker->IsActive()) _lockOnMarker->SetActive(false);
				return;
			}
			Vector3 targetPosition = lockOnTargetTransform->GetPosition();
			Vector3 vecToTarget = targetPosition - cameraTransform->GetPosition();
			vecToTarget.y = 0;
			Vector3 lookVec = cameraTransform->GetLook();
			lookVec.y = 0;

			// y축 회전
			float cosTarget = vecToTarget.Normalize().Dot(lookVec.Normalize());
			if (cosTarget < cos(deadZoneHalfAngleHorizontal * MathHelper::Pi / 180.0f)) {
				float targetAngle = acos(cosTarget) * 180.0f / MathHelper::Pi - 10.0f;
				if (targetAngle > 0.001f) {
					if (lookVec.Cross(vecToTarget).y < 0.0) targetAngle = -targetAngle;

					_transform->Rotate(Vector3(0.0f, targetAngle * rotationSharpness * TIME->DeltaTime(), 0.0f));
				}
			}

			if (!_lockOnMarker->IsActive())
				_lockOnMarker->SetActive(true);
			_lockOnMarker->GetTransform()->SetPosition(targetPosition);


			Vector3 relTargetPos = targetPosition - _pivotPosition;
			float horizontalDist = Vector2(relTargetPos.x, relTargetPos.z).Length();
			float currentPitchToTarget = -atan2(relTargetPos.y, horizontalDist) * (180.0f / MathHelper::Pi);
			currentPitchToTarget = clamp(currentPitchToTarget, pitchLimit.y, pitchLimit.x);
			if (currentPitchToTarget > 0.0f) {
				float pitchDiff = currentPitchToTarget - armTransform->GetLocalRotation().x;
				if (abs(pitchDiff) - deadZoneHalfAngleVertical > 0.001f) {
					float targetPitch = (abs(pitchDiff) - deadZoneHalfAngleVertical) * (pitchDiff < 0 ? -1.0f : 1.0f);
					armTransform->Rotate(Vector3(targetPitch * rotationSharpness * TIME->DeltaTime(), 0.0f, 0.0f));
					_pitch = armTransform->GetLocalRotation().x;
				}
			}
		}
		else if (_lockOnMarker->IsActive()) {
			_lockOnMarker->SetActive(false);
		}
	}

	cameraTransform->LookAtWithNoRoll(_pivotPosition);
}

void TPVCamera::OnDestroy()
{
	cout << "OnDestroy - TPVCamera:" << _id << "\n";

	armTransform.reset();
	cameraTransform.reset();
	ownerObject = {};
	lockOnTarget = {};

	_transform = nullptr;
	_lockOnMarker.reset();
}

void TPVCamera::LoadXML(Bulb::XMLElement compElem)
{
	_armTransformName = compElem.Attribute("Arm");

	_cameraTransformName = compElem.Attribute("Camera");

	const char* tag = compElem.Attribute("InitTargetTag");
	if (tag != 0) initTargetTag = tag;

	Bulb::XMLElement offsetElem = compElem.FirstChildElement("Offset");
	offset.x = offsetElem.FloatAttribute("PosX");
	offset.y = offsetElem.FloatAttribute("PosY");
	offset.z = offsetElem.FloatAttribute("PosZ");
}

void TPVCamera::SaveXML(Bulb::XMLElement compElem)
{
	compElem.SetAttribute("ComponentType", "TPVCamera");

	compElem.SetAttribute("Arm", armTransform->GetGameObject()->GetName().c_str());
	compElem.SetAttribute("Camera", cameraTransform->GetGameObject()->GetName().c_str());
	compElem.SetAttribute("InitTargetTag", initTargetTag.c_str());

	Bulb::XMLElement offsetElem = compElem.InsertNewChildElement("Offset");
	offsetElem.SetAttribute("PosX", offset.x);
	offsetElem.SetAttribute("PosY", offset.y);
	offsetElem.SetAttribute("PosZ", offset.z);
}
