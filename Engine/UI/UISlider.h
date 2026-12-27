#pragma once
#include "UIElement.h"

class BULB_API UISlider : public UIElement
{
	friend class Bulb::UIManager;
public:
	UISlider();
	~UISlider();

	void Init() override;
	void Update() override;
	void OnMouseDown() override;
	void OnMouseUp() override;

	void LoadXML(XMLElement* uiElem) override;

public:
	void SetEntireSize(Bulb::Vector2 size) {
		_transform->SetSize(size);
		_transformBg->SetSize(size);
		_transformFill->SetSize(size);
		_transformFill->SetLocalPosition({ -size.x / 2.0f, 0.0f, 0.0f });
		if (!_isHandleSizeCustom) {
			_handleSize = max(0.0f, size.y);
			_transformHandle->SetSize({ _handleSize, _handleSize });
		}
		_lastSize = size;
		_isDirty = true;
	}

	void SetValue(float value);
	void SetStep(float step);
	float GetStep() const { return _step; }

	void SetValueMinLimit(float value) {
		_min = value;
		_isDirty = true;
	}

	void SetValueMaxLimit(float value) {
		_max = value;
		_isDirty = true;
	}
	void SetInteractable(bool value) {
		_isInteractable = value;
		_isDragging = false;
		_passthroughMouse = !value;
	}
	bool IsInteractable() const { return _isInteractable; }
	void SetHandleActive(bool value);
	void SetHandleSize(float size);

	void SetBackgroundColor(const Bulb::Color color) { _background->SetColor(color); }
	void SetFillColor(const Bulb::Color color) { _fill->SetColor(color); }
	void SetHandleColor(const Bulb::Color color) { _handle->SetColor(color); }

public:
	Event<float> onValueChanged;

private:
	void UpdateValueFromMouse();
	float QuantizeValue(float value) const;

	shared_ptr<UIPanel> _background;
	shared_ptr<UIPanel> _fill;
	shared_ptr<UIPanel> _handle;

	const Bulb::Color _defaultColorBG = { 0.7f, 0.7f, 0.7f, 1.0f };
	const Bulb::Color _defaultColorFill = { 1.0f, 1.0f, 1.0f, 1.0f };
	const Bulb::Color _defaultColorHandle = { 0.15f, 0.15f, 0.15f, 1.0f };

	shared_ptr<UITransform> _transformBg;
	shared_ptr<UITransform> _transformFill;
	shared_ptr<UITransform> _transformHandle;
	Bulb::Vector2 _lastSize = { 0.0f, 0.0f };

	bool _isDirty = true;
	bool _isInteractable = true;
	bool _isDragging = false;
	bool _isHandleActive = true;
	bool _isHandleSizeCustom = false;
	float _handleSize = 20.0f;

	float _value = 5.0f;
	float _min = 0.0f;
	float _max = 10.0f;
	float _step = 0.0f;
};

