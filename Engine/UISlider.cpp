#include "pch.h"
#include "UISlider.h"

UISlider::UISlider() : UIElement(UIType::Slider)
{
	_name = "UISlider";

	_background = UI->CreateUI<UIPanel>();
	_fill = UI->CreateUI<UIPanel>();
}

UISlider::~UISlider()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - UISlider\n";
#endif

	_background.reset();
	_fill.reset();
}

void UISlider::Init()
{
	_transform->SetSize({ 200.0f, 20.0f });
	_transform->SetPivot({ 0.0f, 1.0f });

	_transformBg = _background->GetTransform();
	_transformBg->SetParent(_transform);
	_transformBg->SetSize(_transform->GetSize());
	_background->SetColor(_defaultColorBG);

	_transformFill = _fill->GetTransform();
	_transformFill->SetParent(_transform);
	_transformFill->SetPivot({ 0.0f, 0.5f });
	_transformFill->SetLocalPosition({ -100.0f, 0.0f, 0.0f });
	_transformFill->SetSize(_transform->GetSize());
	_lastSize = _transform->GetSize();
}

void UISlider::Update()
{
	Bulb::Vector2 size = _transform->GetSize();
	if (size.x != _lastSize.x || size.y != _lastSize.y) {
		_transformBg->SetSize(size);
		_transformFill->SetSize(size);
		_transformFill->SetLocalPosition({ -size.x / 2.0f, 0.0f, 0.0f });
		_lastSize = size;
		_isDirty = true;
	}

	if (_isDirty) {
		if (_min > _max) _max = _min;
		if (_max < _min) _min = _max;
		_value = clamp(_value, _min, _max);

		float valueRange = _max - _min;
		float fillWidth = valueRange > 0.0f ? _transform->GetWidth() * (_value - _min) / valueRange : 0.0f;
		_transformFill->SetWidth(fillWidth);

		_isDirty = false;
	}
}

void UISlider::LoadXML(XMLElement* uiElem)
{
	if (uiElem == nullptr) return;

	_transform->LoadXML(uiElem);
	uiElem->QueryFloatAttribute("Min", &_min);
	uiElem->QueryFloatAttribute("Max", &_max);
	uiElem->QueryFloatAttribute("Value", &_value);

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

	_isDirty = true;
}
