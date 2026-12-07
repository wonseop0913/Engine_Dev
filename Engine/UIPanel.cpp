#include "pch.h"
#include "UIPanel.h"

UIPanel::UIPanel() : UIRenderable(UIType::Panel)
{
	_name = "UIPanel";
	SetTexture(L"Tex_Default");
}

UIPanel::~UIPanel()
{
	cout << "Released - UIPanel\n";
}

void UIPanel::LoadXML(XMLElement* uiElem)
{
	if (uiElem == nullptr) return;

	_transform->LoadXML(uiElem);

	const char* texture = uiElem->Attribute("Texture");
	if (texture != nullptr && texture[0] != '\0') {
		SetTexture(Utils::ToWString(texture));
	}

	XMLElement* colorElem = uiElem->FirstChildElement("Color");
	_color = FILEIO->ReadColorXML(colorElem, _color);
}
