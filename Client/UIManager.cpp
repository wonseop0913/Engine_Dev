#include "pch.h"
#include "UIManager.h"


void Client::UIManager::Update()
{
	if (Bulb::InputManager::IsKeyDown(ESC) && !_blockPopUI) {
		PopUI();
	}
}

void Client::UIManager::AddUI(shared_ptr<UIElement> ui)
{
	_elements.push_back(ui);
	if (!ui->IsActive())
		ui->SetActive(true);
	if (Bulb::InputManager::IsMouseCenterFixed()) ShowCursor(TRUE);
	Bulb::InputManager::SetMouseCenterFixMode(false);
}

void Client::UIManager::PopUI()
{
	if (_elements.size() == 0) {
		pauseUIEvent.Execute();
		return;
	}

	shared_ptr<UIElement> lastUI = _elements[_elements.size() - 1];

	if (lastUI->IsActive())
		lastUI->SetActive(false);

	_elements.erase(_elements.begin() + _elements.size() - 1);

	if (_elements.size() == 0) {
		if (!Bulb::InputManager::IsMouseCenterFixed()) ShowCursor(false);
		Bulb::InputManager::SetMouseCenterFixMode(true);
	}
}
