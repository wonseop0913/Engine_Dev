#include "pch.h"
#include "MainScenePauseUIController.h"
#include "Managers.h"

void MainScenePauseUIController::Init()
{
	_pauseUI = UI->CreateUI<UIFrame>();
	_pauseUI->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_pauseUI->GetTransform()->SetSizePercentage({ 0.8f, 0.8f });

	_pauseBackgroundPanel = UI->CreateUI<UIPanel>();
	_pauseBackgroundPanel->SetColor({ 0.2f, 0.2f, 0.2f, 0.5f });
	_pauseBackgroundPanel->GetTransform()->SetParent(_pauseUI->GetTransform());
	_pauseBackgroundPanel->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_pauseBackgroundPanel->GetTransform()->SetSizePercentage({ 1.0f, 1.0f });

	_settingBtns[(int)PauseUIState::SettingInput] = UI->CreateUI<UIButton>();
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetParent(_pauseBackgroundPanel->GetTransform());
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetLocalPosition({ 0.0f, 0.0f, 0.0f });
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetSize({ 200.0f, 160.0f });
	_settingBtns[(int)PauseUIState::SettingInput]->mouseDownEvent += [this]() { this->OnButtonDownInput(); };
	_settingBtns[(int)PauseUIState::SettingInput]->text->SetFont("KoPubBatang");
	_settingBtns[(int)PauseUIState::SettingInput]->text->SetText("입력");

	_settingBtns[(int)PauseUIState::SettingSound] = UI->CreateUI<UIButton>();
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetParent(_pauseBackgroundPanel->GetTransform());
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetLocalPosition({ 0.0f, -160.0f, 0.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetSize({ 200.0f, 160.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->mouseDownEvent += [this]() { this->OnButtonDownSound(); };
	_settingBtns[(int)PauseUIState::SettingSound]->text->SetFont("KoPubBatang");
	_settingBtns[(int)PauseUIState::SettingSound]->text->SetText("사운드");

	_settingBtns[(int)PauseUIState::SettingScreen] = UI->CreateUI<UIButton>();
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetParent(_pauseBackgroundPanel->GetTransform());
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetLocalPosition({ 0.0f, -320.0f, 0.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetSize({ 200.0f, 160.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->mouseDownEvent += [this]() { this->OnButtonDownScreen(); };
	_settingBtns[(int)PauseUIState::SettingScreen]->text->SetFont("KoPubBatang");
	_settingBtns[(int)PauseUIState::SettingScreen]->text->SetText("화면");

	_exitBtn = UI->CreateUI<UIButton>();
	_exitBtn->GetTransform()->SetParent(_pauseBackgroundPanel->GetTransform());
	_exitBtn->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_exitBtn->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_exitBtn->GetTransform()->SetLocalPosition({ 0.0f, -480.0f, 0.0f });
	_exitBtn->GetTransform()->SetSize({ 200.0f, 160.0f });
	_exitBtn->text->SetFont("KoPubBatang");
	_exitBtn->text->SetText("메인메뉴로");

	_pauseUI->SetRenderActive(false);

	Managers::Ui.pauseUIEvent += [this]() {
		this->ActivateUI();
	};

	_btnColorDisabled = _exitBtn->colorDisabled;
	_btnColorHovered = _exitBtn->colorHovered;

	_asOnClickButton = SOUND->LoadSound("Sounds/UI/OnClickButtonGeneral.mp3", false);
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
