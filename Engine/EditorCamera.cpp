#include "pch.h"
#include "EditorCamera.h"

#ifdef BULB_EDITOR

// REGISTER_COMPONENT(EditorCamera)

EditorCamera::~EditorCamera()
{

}

void EditorCamera::Init()
{
	transform = GetTransform();
}

void EditorCamera::Update()
{
	if (Bulb::EditorManager::IsOnPlay()) return;

	if (Bulb::EditorManager::GetInstance()->isNoneMouseMode) {
		float cameraSpeed = Bulb::InputManager::IsKeyPress(KeyValue::SHIFT) ? shiftSpeed : 1.0f;

		// Mouse Delta를 사용하지 않고 키보드 화살표로 각도조절할 수 있도록
		if (Bulb::InputManager::IsKeyPress(KeyValue::UP)) {
			pitch -= TIME->DeltaTime() * cameraSpeed;
		}
		if (Bulb::InputManager::IsKeyPress(KeyValue::DOWN)) {
			pitch += TIME->DeltaTime() * cameraSpeed;
		}
		if (Bulb::InputManager::IsKeyPress(KeyValue::RIGHT)) {
			yaw += TIME->DeltaTime() * cameraSpeed;
		}
		if (Bulb::InputManager::IsKeyPress(KeyValue::LEFT)) {
			yaw -= TIME->DeltaTime() * cameraSpeed;
		}

		XMVECTOR quatPitch = XMQuaternionRotationAxis(XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), pitch);
		XMVECTOR quatYaw = XMQuaternionRotationAxis(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), yaw);

		XMVECTOR quatFinal = XMQuaternionRotationRollPitchYaw(pitch, yaw, 0.0f);

		transform->SetQuaternion(quatFinal);

		if (Bulb::InputManager::IsKeyPress(KeyValue::W))
			transform->Translate(transform->GetLook() * TIME->DeltaTime() * 5.0f);
		if (Bulb::InputManager::IsKeyPress(KeyValue::S))
			transform->Translate(transform->GetLook() * TIME->DeltaTime() * -5.0f);
		if (Bulb::InputManager::IsKeyPress(KeyValue::D))
			transform->Translate(transform->GetRight() * TIME->DeltaTime() * 5.0f);
		if (Bulb::InputManager::IsKeyPress(KeyValue::A))
			transform->Translate(transform->GetRight() * TIME->DeltaTime() * -5.0f);
		if (Bulb::InputManager::IsKeyPress(KeyValue::E))
			transform->Translate(transform->GetUp() * TIME->DeltaTime() * 5.0f);
		if (Bulb::InputManager::IsKeyPress(KeyValue::Q))
			transform->Translate(transform->GetUp() * TIME->DeltaTime() * -5.0f);
	}
	else {
		if (Bulb::InputManager::IsMouseRightButtonPress()) {
			Bulb::Vector2 mouseDelta = Bulb::InputManager::GetMouseDelta();

			yaw += mouseDelta.x * TIME->DeltaTime();
			pitch += mouseDelta.y * TIME->DeltaTime();

			XMVECTOR quatPitch = XMQuaternionRotationAxis(XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), pitch);
			XMVECTOR quatYaw = XMQuaternionRotationAxis(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), yaw);

			XMVECTOR quatFinal = XMQuaternionRotationRollPitchYaw(pitch, yaw, 0.0f);

			transform->SetQuaternion(quatFinal);

			if (Bulb::InputManager::IsKeyPress(KeyValue::W))
				transform->Translate(transform->GetLook() * TIME->DeltaTime() * 5.0f);
			if (Bulb::InputManager::IsKeyPress(KeyValue::S))
				transform->Translate(transform->GetLook() * TIME->DeltaTime() * -5.0f);
			if (Bulb::InputManager::IsKeyPress(KeyValue::D))
				transform->Translate(transform->GetRight() * TIME->DeltaTime() * 5.0f);
			if (Bulb::InputManager::IsKeyPress(KeyValue::A))
				transform->Translate(transform->GetRight() * TIME->DeltaTime() * -5.0f);
			if (Bulb::InputManager::IsKeyPress(KeyValue::E))
				transform->Translate(transform->GetUp() * TIME->DeltaTime() * 5.0f);
			if (Bulb::InputManager::IsKeyPress(KeyValue::Q))
				transform->Translate(transform->GetUp() * TIME->DeltaTime() * -5.0f);
		}
	}
}

void EditorCamera::OnDestroy()
{
	transform.reset();
}

void EditorCamera::MoveToTargetObject(shared_ptr<Transform> target)
{
	Bulb::Vector3 targetPosDir = -transform->GetLook();
	transform->SetPosition(target->GetPosition() + targetPosDir * 5.0f);
}

#endif