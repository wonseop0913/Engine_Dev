#include "pch.h"
#include "UISlider.h"

UISlider::UISlider() : UIElement(UIType::Slider)
{
	_name = "UISlider";

	_background = Bulb::UIManager::CreateUI<UIPanel>();
	_fill = Bulb::UIManager::CreateUI<UIPanel>();
	_handle = Bulb::UIManager::CreateUI<UIPanel>();
}

UISlider::~UISlider()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - UISlider\n";
#endif

	_background.reset();
	_fill.reset();
	_handle.reset();
}

void UISlider::SetValue(float value)
{
	float qunatizedVal = QuantizeValue(value);
	if (qunatizedVal != _value) {
		_value = QuantizeValue(value);
		_isDirty = true;

		onValueChanged.Execute(_value);
	}
}

void UISlider::SetStep(float step)
{
	_step = max(0.0f, step);
	_value = QuantizeValue(_value);
	_isDirty = true;
}

float UISlider::QuantizeValue(float value) const
{
	if (_min > _max)
		return _min;

	value = clamp(value, _min, _max);
	if (_step <= 0.0f)
		return value;

	value = round(value / _step) * _step;
	return clamp(value, _min, _max);
}

void UISlider::Init()
{
	_transform->SetSize({ 200.0f, 20.0f });
	_transform->SetPivot({ 0.0f, 1.0f });

	_transformBg = _background->GetTransform();
	_transformBg->SetParent(_transform);
	_transformBg->SetSize(_transform->GetSize());
	_background->SetColor(_defaultColorBG);
	_background->SetPassthroughMouse(true);

	_transformFill = _fill->GetTransform();
	_transformFill->SetParent(_transform);
	_transformFill->SetPivot({ 0.0f, 0.5f });
	_transformFill->SetLocalPosition({ -100.0f, 0.0f, 0.0f });
	_transformFill->SetSize(_transform->GetSize());
	_fill->SetPassthroughMouse(true);

	_transformHandle = _handle->GetTransform();
	_transformHandle->SetParent(_transform);
	_transformHandle->SetPivot({ 0.5f, 0.5f });
	_transformHandle->SetSize({ _handleSize, _handleSize });
	_transformHandle->SetLocalPosition({ 0.0f, 0.0f, 0.0f });
	_handle->SetColor(_defaultColorHandle);
	_handle->SetPassthroughMouse(true);
	_passthroughMouse = false;

	_lastSize = _transform->GetSize();
}

void UISlider::Update()
{
	Bulb::Vector2 size = _transform->GetSize();
	if (size.x != _lastSize.x || size.y != _lastSize.y) {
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

	if (_isDirty) {
		if (_min > _max) _max = _min;
		if (_max < _min) _min = _max;
		_value = QuantizeValue(_value);

		float valueRange = _max - _min;
		float valuePercentage = valueRange > 0.0f ? (_value - _min) / valueRange : 0.0f;
		float fillWidth = _transform->GetWidth() * valuePercentage;
		_transformFill->SetWidth(fillWidth);
		_transformFill->SetLocalPosition({ -_transform->GetWidth() / 2.0f, 0.0f, 0.0f });
		_transformHandle->SetLocalPosition({
			-_transform->GetWidth() / 2.0f + _transform->GetWidth() * valuePercentage,
			0.0f,
			0.0f
		});

		_isDirty = false;
	}

	if (!_isInteractable || !_isDragging) return;
	if (Bulb::InputManager::IsMouseLeftButtonUp()) {
		_isDragging = false;
	}
	else if (Bulb::InputManager::IsMouseLeftButtonDown() || Bulb::InputManager::IsMouseLeftButtonPress()) {
		UpdateValueFromMouse();
	}
	else {
		_isDragging = false;
	}
}

void UISlider::OnMouseDown()
{
	if (!_isInteractable) return;
	UIElement::OnMouseDown();
	if (_isHovered) {
		_isDragging = true;
		UpdateValueFromMouse();
	}
}

void UISlider::OnMouseUp()
{
	_isDragging = false;
	UIElement::OnMouseUp();
}

void UISlider::UpdateValueFromMouse()
{
	if (!_isInteractable) return;

	Bulb::Vector3 position = _transform->GetPosition();
	float width = _transform->GetWidth();
	float valueRange = _max - _min;
	if (width <= 0.0f || valueRange <= 0.0f) {
		_value = _min;
		_isDirty = true;
		return;
	}

	D3D12_VIEWPORT viewport = GRAPHIC->GetViewport();
	POINT mousePosition = Bulb::InputManager::GetMousePosition();
	float mouseX = mousePosition.x - viewport.Width / 2.0f;
	float left = position.x - width / 2.0f;
	float percentage = clamp((mouseX - left) / width, 0.0f, 1.0f);
	SetValue(_min + valueRange * percentage);
}

void UISlider::SetHandleActive(bool value)
{
	if (_isHandleActive == value) return;
	_isHandleActive = value;
	_handle->SetActive(value);
}

void UISlider::SetHandleSize(float size)
{
	_isHandleSizeCustom = size > 0.0f;
	_handleSize = _isHandleSizeCustom ? size : max(0.0f, _transform->GetHeight());
	_transformHandle->SetSize({ _handleSize, _handleSize });
}

void UISlider::LoadXML(XMLElement* uiElem)
{
	if (uiElem == nullptr) return;

	_transform->LoadXML(uiElem);
	uiElem->QueryFloatAttribute("Min", &_min);
	uiElem->QueryFloatAttribute("Max", &_max);
	uiElem->QueryFloatAttribute("Value", &_value);
	uiElem->QueryFloatAttribute("Step", &_step);
	_step = max(0.0f, _step);
	_value = QuantizeValue(_value);

	XMLElement* backgroundElem = uiElem->FirstChildElement("Background");
	if (backgroundElem != nullptr) {
		const char* texture = backgroundElem->Attribute("Texture");
		if (texture != nullptr && texture[0] != '\0')
			_background->SetTexture(Utils::ToWString(texture));
	}

	XMLElement* backgroundColorElem = uiElem->FirstChildElement("BackgroundColor");
	if (backgroundColorElem == nullptr) {
		if (backgroundElem != nullptr)
			backgroundColorElem = backgroundElem->FirstChildElement("Color");
	}
	_background->SetColor(FILEIO->ReadColorXML(backgroundColorElem, _defaultColorBG));

	XMLElement* fillElem = uiElem->FirstChildElement("Fill");
	if (fillElem != nullptr) {
		const char* texture = fillElem->Attribute("Texture");
		if (texture != nullptr && texture[0] != '\0')
			_fill->SetTexture(Utils::ToWString(texture));
	}

	XMLElement* fillColorElem = uiElem->FirstChildElement("FillColor");
	if (fillColorElem == nullptr) {
		if (fillElem != nullptr)
			fillColorElem = fillElem->FirstChildElement("Color");
	}
	_fill->SetColor(FILEIO->ReadColorXML(fillColorElem, _defaultColorFill));

	XMLElement* handleElem = uiElem->FirstChildElement("Handle");
	if (handleElem != nullptr) {
		SetHandleActive(handleElem->BoolAttribute("Active", true));
		if (handleElem->Attribute("Size") != nullptr)
			SetHandleSize(handleElem->FloatAttribute("Size"));

		const char* texture = handleElem->Attribute("Texture");
		if (texture != nullptr && texture[0] != '\0')
			_handle->SetTexture(Utils::ToWString(texture));

		_handle->SetColor(FILEIO->ReadColorXML(handleElem->FirstChildElement("Color"), _defaultColorHandle));
	}

	SetInteractable(uiElem->BoolAttribute("Interactable", true));

	_isDirty = true;
}
