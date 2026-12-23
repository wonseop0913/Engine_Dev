#include "pch.h"
#include "UIButton.h"

UIButton::UIButton() : UIElement(UIType::Button)
{
	_name = "UIButton";

	background = Bulb::UIManager::CreateUI<UIPanel>();
	text = Bulb::UIManager::CreateUI<UIText>();
}

UIButton::~UIButton()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - UIButton\n";
#endif

	background.reset();
	text.reset();
}

void UIButton::Init()
{
	_transform->SetSize({ 200.0f, 60.0f });

	background->SetColor(colorDefault);
	background->GetTransform()->SetParent(_transform);
	background->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	background->GetTransform()->SetSizePercentage({ 1.0f, 1.0f });
	background->SetPassthroughMouse(true);

	text->GetTransform()->SetParent(_transform);
	text->GetTransform()->SetSizeMode(UISizeMode::RelativeBoth);
	text->GetTransform()->SetSizePercentage({ 1.0f, 1.0f });
	text->SetPassthroughMouse(true);
}

void UIButton::Update()
{

}

void UIButton::OnDestroy()
{
	mouseEnterEvent.Clear();
	mouseExitEvent.Clear();
	mouseDownEvent.Clear();
}

void UIButton::SetButtonActive(bool active)
{
	if (_buttonActive == active) return;

	_buttonActive = active;
	if (!_buttonActive) {
		UIElement::OnMouseExit();
		background->SetColor(colorDisabled);
	}
	else {
		background->SetColor(colorDefault);
	}
}

void UIButton::LoadXML(XMLElement* uiElem)
{
	if (uiElem == nullptr) return;

	_transform->LoadXML(uiElem);

	colorDefault = FILEIO->ReadColorXML(uiElem->FirstChildElement("DefaultColor"), colorDefault);
	colorHovered = FILEIO->ReadColorXML(uiElem->FirstChildElement("HoveredColor"), colorHovered);
	colorClicked = FILEIO->ReadColorXML(uiElem->FirstChildElement("ClickedColor"), colorClicked);
	colorDisabled = FILEIO->ReadColorXML(uiElem->FirstChildElement("DisabledColor"), colorDisabled);
	background->SetColor(colorDefault);

	const char* texture = uiElem->Attribute("Texture");
	if (texture != nullptr && texture[0] != '\0')
		background->SetTexture(Utils::ToWString(texture));

	XMLElement* backgroundElem = uiElem->FirstChildElement("Background");
	if (backgroundElem != nullptr)
		background->LoadXML(backgroundElem);

	XMLElement* textElem = uiElem->FirstChildElement("Text");
	if (textElem != nullptr) {
		text->LoadXML(textElem);
	}
	else {
		const char* textValue = uiElem->Attribute("Text");
		if (textValue != nullptr)
			text->SetText(textValue);
	}

	if (!uiElem->BoolAttribute("Active", true))
		SetButtonActive(false);
}

void UIButton::OnMouseEnter()
{
	UIElement::OnMouseEnter();
	if (!_buttonActive) return;
	background->SetColor(colorHovered);
	mouseEnterEvent.Execute();
}

void UIButton::OnMouseExit()
{
	UIElement::OnMouseExit();
	if (!_buttonActive) return;
	background->SetColor(colorDefault);
	mouseExitEvent.Execute();
}

void UIButton::OnMouseDown()
{
	if (!_buttonActive) return;
	UIElement::OnMouseDown();
	background->SetColor(colorClicked);
	mouseDownEvent.Execute();
}

void UIButton::OnMouseUp()
{
	if (!_buttonActive) return;
	UIElement::OnMouseUp();
	background->SetColor(_isHovered ? colorHovered : colorDefault);
	mouseUpEvent.Execute();
}
