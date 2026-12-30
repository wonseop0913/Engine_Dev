#include "pch.h"
#include "MiddleGateLeverScript.h"
#include "PlayerScript.h"

REGISTER_COMPONENT(MiddleGateLeverScript)

MiddleGateLeverScript::~MiddleGateLeverScript()
{

}

void MiddleGateLeverScript::Init()
{
	if (auto gate = Bulb::SceneManager::GetObject("MiddleGate"))
		_gateObj = gate->GetHandle();
	_stickTransform = GetTransform()->GetChild("Stick");

	GetGameObject()->SetTag("Interactable");

	_leverAs = GetGameObject()->GetComponent<AudioSource>();
}

void MiddleGateLeverScript::Update()
{
	if (_gateMoveTime > 0.0f) {
		if (auto* gate = GameObject::Resolve(_gateObj)) {
			_gateMoveTime -= TIME->DeltaTime();
			gate->GetTransform()->Translate({ 0, 0, TIME->DeltaTime() / 5.0f });
		}
		else _gateMoveTime = 0.0f;
	}

	if (_stickRotate) {
		if (_stickTransform->GetLocalRotation().x <= -45.0f) {
			_stickTransform->SetLocalRotation({ -45.0f, 0.0f, 0.0f });
			_stickRotate = false;
		}
		else {
			_stickTransform->Rotate(Bulb::Vector3(-TIME->DeltaTime() * 3.0f, 0.0f, 0.0f));
		}
	}
}

void MiddleGateLeverScript::OnDestroy()
{
	_gateObj = {};
	_stickTransform.reset();
	_leverAs = nullptr;
}

void MiddleGateLeverScript::LoadXML(Bulb::XMLElement compElem)
{

}

void MiddleGateLeverScript::SaveXML(Bulb::XMLElement compElem)
{
	compElem.SetAttribute("ComponentType", "MiddleGateLeverScript");
}

void MiddleGateLeverScript::Interact(shared_ptr<GameObject> opponent)
{
	if (_isGateOpened) return;
	auto* gate = GameObject::Resolve(_gateObj);
	if (gate == nullptr || opponent == nullptr) return;

	isInteractable = false;

	_gateMoveTime = 10.0f;
	_stickRotate = true;
	_isGateOpened = true;

	auto* playerTransform = opponent->GetTransform();
	Bulb::Vector3 pos = GetTransform()->GetPosition();
	Bulb::Vector3 playerPos = playerTransform->GetPosition();
	pos.y = playerPos.y;
	playerPos = pos - Bulb::Vector3{ 1.0f, 0.0f, 0.0f };

	playerTransform->SetPosition(playerPos);
	playerTransform->LookAtWithNoRoll(playerPos - (pos - playerPos));
	opponent->GetComponent<PlayerScript>()->SetState(PlayerState::INTERACT);

	_leverAs->Play();
	if (auto* gateAs = gate->GetComponent<AudioSource>())
		gateAs->Play();
}
