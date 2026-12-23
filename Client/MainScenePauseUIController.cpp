#include "pch.h"
#include "MainScenePauseUIController.h"
#include "Managers.h"

void MainScenePauseUIController::Init()
{
	Bulb::UIManager::ReadUIData("UI\\IngamePauseUI.xml");

	_pauseUI = static_pointer_cast<UIFrame>(Bulb::UIManager::GetUI("PauseRoot"));
	_settingBtns[(int)PauseUIState::SettingInput] = static_pointer_cast<UIButton>(Bulb::UIManager::GetUI("PauseSettingInput"));
	_settingBtns[(int)PauseUIState::SettingSound] = static_pointer_cast<UIButton>(Bulb::UIManager::GetUI("PauseSettingSound"));
	_settingBtns[(int)PauseUIState::SettingScreen] = static_pointer_cast<UIButton>(Bulb::UIManager::GetUI("PauseSettingScreen"));
	_exitBtn = static_pointer_cast<UIButton>(Bulb::UIManager::GetUI("PauseExit"));
	_settingContentInput = static_pointer_cast<UIFrame>(Bulb::UIManager::GetUI("PauseSettingContentInput"));
	_settingContentSound = static_pointer_cast<UIFrame>(Bulb::UIManager::GetUI("PauseSettingContentSound"));
	_settingContentScreen = static_pointer_cast<UIFrame>(Bulb::UIManager::GetUI("PauseSettingContentScreen"));
	_mouseSensitivitySlider = static_pointer_cast<UISlider>(Bulb::UIManager::GetUI("PauseMouseSensitivitySlider"));
	_mouseSensitivityText = static_pointer_cast<UIText>(Bulb::UIManager::GetUI("PauseMouseSensitivityValue"));
	_masterVolumeSlider = static_pointer_cast<UISlider>(Bulb::UIManager::GetUI("PauseMasterVolumeSlider"));
	_masterVolumeText = static_pointer_cast<UIText>(Bulb::UIManager::GetUI("PauseMasterVolumeValue"));

	if (_pauseUI == nullptr || _exitBtn == nullptr ||
		_settingBtns[(int)PauseUIState::SettingInput] == nullptr ||
		_settingBtns[(int)PauseUIState::SettingSound] == nullptr ||
		_settingBtns[(int)PauseUIState::SettingScreen] == nullptr ||
		_settingContentInput == nullptr || _settingContentSound == nullptr ||
		_settingContentScreen == nullptr || _mouseSensitivitySlider == nullptr ||
		_masterVolumeSlider == nullptr) {
		Bulb::DebugManager::ErrorLog("Pause UI data is missing one or more required UI IDs.");
		return;
	}

	float categoryBtnHeight = _pauseUI->GetTransform()->GetSize().y / 4.0f;
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetLocalPosition({ 0.0f, 0.0f, 0.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight, 0.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight * 2.0f, 0.0f });
	_exitBtn->GetTransform()->SetLocalPosition({ 0.0f, -categoryBtnHeight * 3.0f, 0.0f });

	_settingContentInput->SetActive(false);
	_settingContentSound->SetActive(false);
	_settingContentScreen->SetActive(false);
	_mouseSensitivitySlider->SetInteractable(false);
	_masterVolumeSlider->SetInteractable(false);

	// 마우스 감도 슬라이더
	_mouseSensitivitySlider->onValueChanged += [this](float value) { this->OnMouseSensitivityValueChanged(value); };
	_masterVolumeSlider->onValueChanged += [this](float value) { this->OnMainVolumeValueChanged(value); };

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

	_asOnHoverButton = Bulb::SoundManager::LoadSound("Sounds/UI/ButtonHoveredGeneral.mp3", false);
	_asOnHoverButton->SetMode(AudioClip::SpatialMode::TwoDimensional);
	_asOnClickButton = Bulb::SoundManager::LoadSound("Sounds/UI/ButtonClickGeneral.mp3", false);
	_asOnClickButton->SetMode(AudioClip::SpatialMode::TwoDimensional);
}

void MainScenePauseUIController::Update()
{
	if (Bulb::InputManager::IsKeyDown(KeyValue::ESC) &&
		_isAnySettingActivated) {
		Managers::Ui.BlockPopUI(false);

		SetState(PauseUIState::Idle);
		ShowSettingContent(PauseUIState::Idle);
		_mouseSensitivitySlider->SetInteractable(false);
		_masterVolumeSlider->SetInteractable(false);
		_isAnySettingActivated = false;

		for (auto& btn : _settingBtns)
			btn->SetButtonActive(true);
		_exitBtn->SetButtonActive(true);
	}
}

void MainScenePauseUIController::ActivateUI()
{
	{
		if (_tpvCamera == nullptr)
			_tpvCamera = Bulb::RenderManager::GetObjectWithTag("TPVCamera")->GetComponent<TPVCamera>();
		_mouseSensitivitySlider->SetValue(_tpvCamera->sensitivity);

		_masterVolumeSlider->SetValue(Bulb::SoundManager::GetMasterVolume() * 100.0f);
	}

	Managers::Ui.AddUI(_pauseUI);
}

void MainScenePauseUIController::OnButtonDownGeneral()
{
	Bulb::SoundManager::PlaySound(_asOnClickButton);
	Managers::Ui.BlockPopUI(true);
	_isAnySettingActivated = true;

	for (auto& btn : _settingBtns)
		btn->SetButtonActive(false);
	_exitBtn->SetButtonActive(false);
}

void MainScenePauseUIController::OnButtonDownInput()
{
	SetState(PauseUIState::SettingInput);
	ShowSettingContent(PauseUIState::SettingInput);
	_mouseSensitivitySlider->SetInteractable(true);
	OnButtonDownGeneral();
}

void MainScenePauseUIController::OnButtonDownSound()
{
	SetState(PauseUIState::SettingSound);
	ShowSettingContent(PauseUIState::SettingSound);
	_masterVolumeSlider->SetInteractable(true);
	OnButtonDownGeneral();
}

void MainScenePauseUIController::OnButtonDownScreen()
{
	SetState(PauseUIState::SettingScreen);
	ShowSettingContent(PauseUIState::SettingScreen);
	OnButtonDownGeneral();
}

void MainScenePauseUIController::OnButtonHoverGeneral()
{
	Bulb::SoundManager::PlaySound(_asOnHoverButton);
}

void MainScenePauseUIController::OnButtonHoverInput()
{
	OnButtonHoverGeneral();
	if (!_isAnySettingActivated)
		ShowSettingContent(PauseUIState::SettingInput);
}

void MainScenePauseUIController::OnButtonHoverSound()
{
	OnButtonHoverGeneral();
	if (!_isAnySettingActivated)
		ShowSettingContent(PauseUIState::SettingSound);
}

void MainScenePauseUIController::OnButtonHoverScreen()
{
	OnButtonHoverGeneral();
	if (!_isAnySettingActivated)
		ShowSettingContent(PauseUIState::SettingScreen);
}

void MainScenePauseUIController::ShowSettingContent(PauseUIState state)
{
	if (_visibleContentState == state) return;

	switch (_visibleContentState) {
	case PauseUIState::SettingInput: _settingContentInput->SetActive(false); break;
	case PauseUIState::SettingSound: _settingContentSound->SetActive(false); break;
	case PauseUIState::SettingScreen: _settingContentScreen->SetActive(false); break;
	default: break;
	}

	switch (state) {
	case PauseUIState::SettingInput: _settingContentInput->SetActive(true); break;
	case PauseUIState::SettingSound: _settingContentSound->SetActive(true); break;
	case PauseUIState::SettingScreen: _settingContentScreen->SetActive(true); break;
	default: break;
	}

	_visibleContentState = state;
}

void MainScenePauseUIController::OnMouseSensitivityValueChanged(float value)
{
	_tpvCamera->sensitivity = value;
	_mouseSensitivityText->SetText(to_string((int)value));
}

void MainScenePauseUIController::OnMainVolumeValueChanged(float value)
{
	Bulb::SoundManager::SetMasterVolume(value / 100.0f);
	_masterVolumeText->SetText(to_string((int)value));
}
