#include "pch.h"
#include "SavePointFlag.h"
#include "Managers.h"

REGISTER_COMPONENT(SavePointFlag)

void SavePointFlag::Init()
{
	_checkPointUI = Bulb::UIManager::CreateUI<UIFrame>();
	_checkPointUI->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_checkPointUI->GetTransform()->SetSizePercentage({ 0.8f, 0.8f });

	_backgroundPanel = Bulb::UIManager::CreateUI<UIPanel>();
	_backgroundPanel->SetColor({ 0.2f, 0.2f, 0.2f, 0.5f });
	_backgroundPanel->GetTransform()->SetParent(_checkPointUI->GetTransform());
	_backgroundPanel->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	_backgroundPanel->GetTransform()->SetSizePercentage({ 1.0f, 1.0f });

	_titleText = Bulb::UIManager::CreateUI<UIText>();
	_titleText->GetTransform()->SetParent(_backgroundPanel->GetTransform());
	_titleText->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_titleText->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_titleText->GetTransform()->SetLocalPosition({ 20.0f, -20.0f, 0.0f });
	_titleText->SetSize({ 800.0f, 30.0f });
	_titleText->SetFont(L"KoPubBatang");
	_titleText->SetFontSize(30);
	_titleText->SetText(L"레벨업");
	_titleText->SetTextAlignmentHorizontal(TextAlignmentHorizontal::Left);

	_levelText = Bulb::UIManager::CreateUI<UIText>();
	_levelText->GetTransform()->SetParent(_backgroundPanel->GetTransform());
	_levelText->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_levelText->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_levelText->GetTransform()->SetLocalPosition({ 20.0f, -60.0f, 0.0f });
	_levelText->SetSize({ 800.0f, 30.0f });
	_levelText->SetFont(L"KoPubBatang");
	_levelText->SetFontSize(24);
	_levelText->SetText(L"");
	_levelText->SetTextAlignmentHorizontal(TextAlignmentHorizontal::Left);

	_currencyText = Bulb::UIManager::CreateUI<UIText>();
	_currencyText->GetTransform()->SetParent(_backgroundPanel->GetTransform());
	_currencyText->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_currencyText->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_currencyText->GetTransform()->SetLocalPosition({ 20.0f, -100.0f, 0.0f });
	_currencyText->SetSize({ 800.0f, 30.0f });
	_currencyText->SetFont(L"KoPubBatang");
	_currencyText->SetFontSize(24);
	_currencyText->SetText(L"");
	_currencyText->SetTextAlignmentHorizontal(TextAlignmentHorizontal::Left);

	_levelUpCostText = Bulb::UIManager::CreateUI<UIText>();
	_levelUpCostText->GetTransform()->SetParent(_backgroundPanel->GetTransform());
	_levelUpCostText->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_levelUpCostText->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_levelUpCostText->GetTransform()->SetLocalPosition({ 20.0f, -140.0f, 0.0f });
	_levelUpCostText->SetSize({ 800.0f, 30.0f });
	_levelUpCostText->SetFont(L"KoPubBatang");
	_levelUpCostText->SetFontSize(24);
	_levelUpCostText->SetText(L"");
	_levelUpCostText->SetTextAlignmentHorizontal(TextAlignmentHorizontal::Left);

	_levelUpBtn = Bulb::UIManager::CreateUI<UIButton>();
	_levelUpBtn->GetTransform()->SetParent(_backgroundPanel->GetTransform());
	_levelUpBtn->GetTransform()->SetPivot({ 0.0f, 1.0f });
	_levelUpBtn->GetTransform()->SetAnchor(UIAnchorMode::LeftTop);
	_levelUpBtn->GetTransform()->SetLocalPosition({ 20.0f, -180.0f, -1.0f });
	_levelUpBtn->GetTransform()->SetSize({ 200.0f, 75.0f });
	_levelUpBtn->text->SetFont("Georgia");
	_levelUpBtn->text->SetText("Up");
	_levelUpBtn->mouseUpEvent += [this]() { OnClickedLevelUpButton(); };
	_levelUpBtn->SetButtonActive(false);

	_checkPointUI->SetActive(false);

	GetGameObject()->SetTag("Interactable");
}

void SavePointFlag::OnDestroy()
{

}

void SavePointFlag::LoadXML(Bulb::XMLElement compElem)
{

}

void SavePointFlag::SaveXML(Bulb::XMLElement compElem)
{
	compElem.SetAttribute("ComponentType", "SavePointFlag");
}

void SavePointFlag::Interact(shared_ptr<GameObject> opponent)
{
	UpdateLevelUpUI();
	Managers::Ui.AddUI(_checkPointUI);
}

void SavePointFlag::OnClickedLevelUpButton()
{
	Managers::Game.LevelUp();
	UpdateLevelUpUI();
}


void SavePointFlag::UpdateLevelUpUI()
{
	_levelText->SetText(to_string(Managers::Game.GetLevel()));
	_currencyText->SetText("보유 경험치: " + to_string(Managers::Game.GetCurrency()));
	_levelUpCostText->SetText("레벨업 필요 경험치: " + to_string(Managers::Game.GetLevelUpCost()));
	_levelUpBtn->SetButtonActive(Managers::Game.IsLevelUpAvailable());
}
