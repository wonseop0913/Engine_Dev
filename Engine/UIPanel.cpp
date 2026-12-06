#include "pch.h"
#include "UIPanel.h"

UIPanel::UIPanel() : UIElement(UIType::Panel)
{
	_name = "UIPanel";
	SetTexture(L"Tex_Default");
}

UIPanel::UIPanel(UIType type) : UIElement((UINT)UIType::Panel | (UINT)type)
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

void UIPanel::Render(ID3D12GraphicsCommandList* cmdList)
{

}

void UIPanel::OnMouseEnter()
{

}

void UIPanel::OnMouseExit()
{

}

void UIPanel::SetTexture(shared_ptr<Texture> texture)
{
	if (texture == nullptr) {
		SetTexture(L"Tex_Default");
		return;
	}

	_textureSrvHeapIndex = texture->GetSRVHeapIndex();
	_textureName = texture->GetName();
}

void UIPanel::SetTexture(wstring textureName)
{
	auto texture = RESOURCE->Get<Texture>(textureName);
	if (texture == nullptr) {
		if (filesystem::exists(textureName)) {
			texture = make_shared<Texture>(textureName);
			RESOURCE->Add(textureName, texture);
		}
		else
			texture = RESOURCE->Get<Texture>(L"Tex_Default");
	}

	_textureSrvHeapIndex = texture->GetSRVHeapIndex();
	_textureName = Utils::ToString(textureName);
}
