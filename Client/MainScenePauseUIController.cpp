#include "pch.h"
#include "MainScenePauseUIController.h"
#include "Managers.h"

void MainScenePauseUIController::Init()
{
	UI->ReadUIData("UI\\IngamePauseUI.xml");

	_pauseUI = static_pointer_cast<UIFrame>(UI->GetUI("PauseRoot"));
	_settingBtns[(int)PauseUIState::SettingInput] = static_pointer_cast<UIButton>(UI->GetUI("PauseSettingInput"));
	_settingBtns[(int)PauseUIState::SettingSound] = static_pointer_cast<UIButton>(UI->GetUI("PauseSettingSound"));
	_settingBtns[(int)PauseUIState::SettingScreen] = static_pointer_cast<UIButton>(UI->GetUI("PauseSettingScreen"));
	_exitBtn = static_pointer_cast<UIButton>(UI->GetUI("PauseExit"));

	float categoryBtnHeight = _pauseUI->GetTransform()->GetSize().y / 4.0f;
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight * 0, 0.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight * 1, 0.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight * 2, 0.0f });
	_exitBtn->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight * 3, 0.0f });

	if (_pauseUI == nullptr || _exitBtn == nullptr ||
		_settingBtns[(int)PauseUIState::SettingInput] == nullptr ||
		_settingBtns[(int)PauseUIState::SettingSound] == nullptr ||
		_settingBtns[(int)PauseUIState::SettingScreen] == nullptr) {
		DEBUG->ErrorLog("Pause UI data is missing one or more required UI IDs.");
		return;
	}

	_settingBtns[(int)PauseUIState::SettingInput]->mouseEnterEvent += [this]() { this->OnButtonHoverInput(); };
	_settingBtns[(int)PauseUIState::SettingInput]->mouseDownEvent += [this]() { this->OnButtonDownInput(); };

	_settingBtns[(int)PauseUIState::SettingSound]->mouseEnterEvent += [this]() { this->OnButtonHoverSound(); };
	_settingBtns[(int)PauseUIState::SettingSound]->mouseDownEvent += [this]() { this->OnButtonDownSound(); };

	_settingBtns[(int)PauseUIState::SettingScreen]->mouseEnterEvent += [this]() { this->OnButtonHoverScreen(); };
	_settingBtns[(int)PauseUIState::SettingScreen]->mouseDownEvent += [this]() { this->OnButtonDownScreen(); };

	_pauseUI->SetActive(false);

	Managers::Ui.pauseUIEvent += [this]() {
		this->ActivateUI();
	};

	_btnColorDisabled = _exitBtn->colorDisabled;
	_btnColorHovered = _exitBtn->colorHovered;

	_asOnHoverButton = SOUND->LoadSound("Sounds/UI/ButtonHoveredGeneral.mp3", false);
	_asOnHoverButton->SetMode(AudioClip::SpatialMode::TwoDimensional);
	_asOnClickButton = SOUND->LoadSound("Sounds/UI/ButtonClickGeneral.mp3", false);
	_asOnClickButton->SetMode(AudioClip::SpatialMode::TwoDimensional);
}

void MainScenePauseUIController::Update()
{
	if (INPUTM->IsKeyDown(KeyValue::ESC) &&
		_isAnySettingActivated) {
		Managers::Ui.BlockPopUI(false);

		SetState(PauseUIState::Idle);

		for (auto& btn : _settingBtns)
			btn->SetButtonActive(true);
		_exitBtn->SetButtonActive(true);
	}
}

void MainScenePauseUIController::ActivateUI()
{
	Managers::Ui.AddUI(_pauseUI);
}

void MainScenePauseUIController::OnButtonDownGeneral()
{
	SOUND->PlaySound(_asOnClickButton);
	Managers::Ui.BlockPopUI(true);
	_isAnySettingActivated = true;

	for (auto& btn : _settingBtns)
		btn->SetButtonActive(false);
	_exitBtn->SetButtonActive(false);
}

void MainScenePauseUIController::OnButtonDownInput()
{
	SetState(PauseUIState::SettingInput);
	OnButtonDownGeneral();
}

void MainScenePauseUIController::OnButtonDownSound()
{
	SetState(PauseUIState::SettingSound);
	OnButtonDownGeneral();
}

void MainScenePauseUIController::OnButtonDownScreen()
{
	SetState(PauseUIState::SettingScreen);
	OnButtonDownGeneral();
}

void MainScenePauseUIController::OnButtonHoverGeneral()
{
	SOUND->PlaySound(_asOnHoverButton);
}

void MainScenePauseUIController::OnButtonHoverInput()
{
	OnButtonHoverGeneral();
}

void MainScenePauseUIController::OnButtonHoverSound()
{
	OnButtonHoverGeneral();
}

void MainScenePauseUIController::OnButtonHoverScreen()
{
	OnButtonHoverGeneral();
}
