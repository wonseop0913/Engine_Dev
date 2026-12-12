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

	_pauseUICategories = UI->CreateUI<UIFrame>();
	_pauseUICategories->GetTransform()->SetParent(_pauseBackgroundPanel->GetTransform());
	_pauseUICategories->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_pauseUICategories->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_pauseUICategories->GetTransform()->SetLocalPosition({ 0.0f, 0.0f, 0.0f });
	_pauseUICategories->GetTransform()->SetSizeMode(UISizeMode::RelativeY);
	_pauseUICategories->GetTransform()->SetSizePercentage({ 1.0f, 1.0f });
	_pauseUICategories->GetTransform()->SetSize({ 200.0f, 0.0f });
	float categoriesHeight = _pauseUICategories->GetTransform()->GetHeight() / 4.0f;

	_settingBtns[(int)PauseUIState::SettingInput] = UI->CreateUI<UIButton>();
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetParent(_pauseUICategories->GetTransform());
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetSizePercentage({ 1.0f, 1.0f / 4.0f });
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_settingBtns[(int)PauseUIState::SettingInput]->GetTransform()->SetLocalPosition({ 0.0f, 0.0f, 0.0f });
	_settingBtns[(int)PauseUIState::SettingInput]->mouseEnterEvent += [this]() { this->OnButtonHoverInput(); };
	_settingBtns[(int)PauseUIState::SettingInput]->mouseDownEvent += [this]() { this->OnButtonDownInput(); };
	_settingBtns[(int)PauseUIState::SettingInput]->text->SetFont("KoPubBatang");
	_settingBtns[(int)PauseUIState::SettingInput]->text->SetText("입력");

	_settingBtns[(int)PauseUIState::SettingSound] = UI->CreateUI<UIButton>();
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetParent(_pauseUICategories->GetTransform());
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetSizePercentage({ 1.0f, 1.0f / 4.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_settingBtns[(int)PauseUIState::SettingSound]->GetTransform()->SetLocalPosition({ 0.0f, -categoriesHeight, 0.0f });
	_settingBtns[(int)PauseUIState::SettingSound]->mouseEnterEvent += [this]() { this->OnButtonHoverSound(); };
	_settingBtns[(int)PauseUIState::SettingSound]->mouseDownEvent += [this]() { this->OnButtonDownSound(); };
	_settingBtns[(int)PauseUIState::SettingSound]->text->SetFont("KoPubBatang");
	_settingBtns[(int)PauseUIState::SettingSound]->text->SetText("사운드");

	_settingBtns[(int)PauseUIState::SettingScreen] = UI->CreateUI<UIButton>();
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetParent(_pauseUICategories->GetTransform());
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetSizePercentage({ 1.0f, 1.0f / 4.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_settingBtns[(int)PauseUIState::SettingScreen]->GetTransform()->SetLocalPosition({ 0.0f, -categoriesHeight * 2.0f, 0.0f });
	_settingBtns[(int)PauseUIState::SettingScreen]->mouseEnterEvent += [this]() { this->OnButtonHoverScreen(); };
	_settingBtns[(int)PauseUIState::SettingScreen]->mouseDownEvent += [this]() { this->OnButtonDownScreen(); };
	_settingBtns[(int)PauseUIState::SettingScreen]->text->SetFont("KoPubBatang");
	_settingBtns[(int)PauseUIState::SettingScreen]->text->SetText("화면");

	_exitBtn = UI->CreateUI<UIButton>();
	_exitBtn->GetTransform()->SetParent(_pauseUICategories->GetTransform());
	_exitBtn->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_exitBtn->GetTransform()->SetSizePercentage({ 1.0f, 1.0f / 4.0f });
	_exitBtn->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_exitBtn->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_exitBtn->GetTransform()->SetLocalPosition({ 0.0f, -categoriesHeight * 3.0f, 0.0f });
	_exitBtn->text->SetFont("KoPubBatang");
	_exitBtn->text->SetText("메인메뉴로");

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
