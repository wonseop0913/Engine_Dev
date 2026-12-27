#include "pch.h"
#include "UIRenderable.h"

UIRenderable::UIRenderable(UIType uiType) : UIElement(uiType)
{

}

void UIRenderable::SetTexture(shared_ptr<Texture> texture)
{
	if (texture == nullptr) {
		SetTexture(L"Tex_Default");
		return;
	}

	_textureSrvHeapIndex = texture->GetSRVHeapIndex();
	_textureName = texture->GetName();
}

void UIRenderable::SetTexture(wstring textureName)
{
	auto texture = Bulb::ResourceManager::Get<Texture>(textureName);
	if (texture == nullptr) {
		if (filesystem::exists(textureName)) {
			texture = make_shared<Texture>(textureName);
			Bulb::ResourceManager::Add(textureName, texture);
		}
		else
			texture = Bulb::ResourceManager::Get<Texture>(L"Tex_Default");
	}

	_textureSrvHeapIndex = texture->GetSRVHeapIndex();
	_textureName = Utils::ToString(textureName);
}
