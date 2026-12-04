#pragma once
#include "UIElement.h"

class BULB_API UISlider : public UIElement
{
	friend class UIManager;
public:
	UISlider();
	~UISlider();

	void Init() override;
	void Update() override;

	void LoadXML(XMLElement* uiElem) override;

public:
	void SetEntireSize(Bulb::Vector2 size) {
		_transform->SetSize(size);
		_transformBg->SetSize(size);
		_transformFill->SetSize(size);
		_transformFill->SetLocalPosition({ -size.x / 2.0f, 0.0f, 0.0f });
		_lastSize = size;
	}

	void SetValue(float value) {
		_value = value;
		_isDirty = true;
	}

	void SetValueMinLimit(float value) {
		_min = value;
		_isDirty = true;
	}

	void SetValueMaxLimit(float value) {
		_max = value;
		_isDirty = true;
	}

	void SetBackgroundColor(const Bulb::Color color) { _background->SetColor(color); }
	void SetFillColor(const Bulb::Color color) { _fill->SetColor(color); }

private:
	shared_ptr<UIPanel> _background;
	shared_ptr<UIPanel> _fill;

	const Bulb::Color _defaultColorBG = { 0.7f, 0.7f, 0.7f, 1.0f };
	const Bulb::Color _defaultColorFill = { 1.0f, 1.0f, 1.0f, 1.0f };

	shared_ptr<UITransform> _transformBg;
	shared_ptr<UITransform> _transformFill;
	Bulb::Vector2 _lastSize = { 0.0f, 0.0f };

	bool _isDirty = true;

	float _value = 5.0f;
	float _min = 0.0f;
	float _max = 10.0f;
};

