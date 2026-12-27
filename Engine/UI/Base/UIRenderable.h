#pragma once
#include "UIElement.h"

class BULB_API UIRenderable : public UIElement
{
	friend class Bulb::UIManager;
protected:
	UIRenderable(UIType uiType);

public:
	virtual void Render(ID3D12GraphicsCommandList* cmdList) {}

public:
	void SetTexture(shared_ptr<Texture> texture);
	void SetTexture(wstring textureName);

	void SetColor(const Bulb::Color color) { _color = color; }
	Bulb::Color GetColor() { return _color; }

protected:
	Bulb::Color _color = { 1.0f, 1.0f, 1.0f, 1.0f };

	string _textureName;
	int _textureSrvHeapIndex;
};
