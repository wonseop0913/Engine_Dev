#include "pch.h"
#include "UITransform.h"

UITransform::UITransform(shared_ptr<UIElement> element)
{
	_element = element;
}

UITransform::~UITransform()
{
	cout << "Released - UITransform\n";
}

void UITransform::UpdateTransform()
{
	if (!_isDirty) return;

	CalcAnchoredLocalPosition();
	if (_sizeMode != UISizeMode::Absolute) {
		Bulb::Vector2 parentSize;
		if (_parent != nullptr)
			parentSize = _parent->GetSize();
		else
			parentSize = { GRAPHIC->GetViewport().Width, GRAPHIC->GetViewport().Height };

		if (_sizeMode == UISizeMode::RelativeX || _sizeMode == UISizeMode::RelativeBoth)
			_size.x = parentSize.x * _relativeSize.x;
		if (_sizeMode == UISizeMode::RelativeY || _sizeMode == UISizeMode::RelativeBoth)
			_size.y = parentSize.y * _relativeSize.y;
	}

	//if (_parent != nullptr) {
	//	_position = _parent->GetPosition() + _localPosition;
	//}
	//else {
	//	_position = _localPosition;
	//}

	_isDirty = false;
	for (auto& child : _childs) {
		child->SetDirtyFlag();
	}
}

void UITransform::OnResolutionUpdate()
{
	SetDirtyFlag();
}

void UITransform::LoadXML(XMLElement* uiElem)
{
	if (uiElem == nullptr) return;

	XMLElement* pivotElem = uiElem->FirstChildElement("Pivot");
	if (pivotElem != nullptr) {
		Bulb::Vector2 pivot = _pivot;
		pivotElem->QueryFloatAttribute("x", &pivot.x);
		pivotElem->QueryFloatAttribute("y", &pivot.y);
		SetPivot(pivot);
	}

	XMLElement* anchorElem = uiElem->FirstChildElement("Anchor");
	if (anchorElem != nullptr) {
		const char* anchor = anchorElem->Attribute("Mode");
		if (anchor != nullptr) {
			string anchorMode(anchor);
			if (anchorMode == "LeftTop") SetAnchor(UIAnchorMode::LeftTop);
			else if (anchorMode == "CenterTop") SetAnchor(UIAnchorMode::CenterTop);
			else if (anchorMode == "RightTop") SetAnchor(UIAnchorMode::RightTop);
			else if (anchorMode == "LeftMid") SetAnchor(UIAnchorMode::LeftMid);
			else if (anchorMode == "CenterMid") SetAnchor(UIAnchorMode::CenterMid);
			else if (anchorMode == "RightMid") SetAnchor(UIAnchorMode::RightMid);
			else if (anchorMode == "LeftBot") SetAnchor(UIAnchorMode::LeftBot);
			else if (anchorMode == "CenterBot") SetAnchor(UIAnchorMode::CenterBot);
			else if (anchorMode == "RightBot") SetAnchor(UIAnchorMode::RightBot);
		}
	}

	XMLElement* positionElem = uiElem->FirstChildElement("Position");
	if (positionElem != nullptr) {
		Bulb::Vector3 position = _localPosition;
		positionElem->QueryFloatAttribute("x", &position.x);
		positionElem->QueryFloatAttribute("y", &position.y);
		positionElem->QueryFloatAttribute("z", &position.z);
		SetLocalPosition(position);
	}

	XMLElement* sizeElem = uiElem->FirstChildElement("Size");
	if (sizeElem != nullptr) {
		const char* mode = sizeElem->Attribute("Mode");
		if (mode != nullptr) {
			string sizeMode(mode);
			if (sizeMode == "RelativeX") SetSizeMode(UISizeMode::RelativeX);
			else if (sizeMode == "RelativeY") SetSizeMode(UISizeMode::RelativeY);
			else if (sizeMode == "RelativeBoth") SetSizeMode(UISizeMode::RelativeBoth);
			else SetSizeMode(UISizeMode::Absolute);
		}

		if (_sizeMode != UISizeMode::RelativeBoth) {
			Bulb::Vector2 size = _size;
			sizeElem->QueryFloatAttribute("x", &size.x);
			sizeElem->QueryFloatAttribute("y", &size.y);
			SetSize(size);
		}

		if (_sizeMode != UISizeMode::Absolute) {
			Bulb::Vector2 percentage = { 1.0f, 1.0f };
			sizeElem->QueryFloatAttribute("PercentX", &percentage.x);
			sizeElem->QueryFloatAttribute("PercentY", &percentage.y);
			SetSizePercentage(percentage);
		}
	}

	bool dynamicPosition = _isDynamicPosition;
	if (uiElem->QueryBoolAttribute("DynamicPosition", &dynamicPosition) == XML_SUCCESS)
		SetDynamicPosition(dynamicPosition);

	SetDirtyFlag();
}

void UITransform::SetPivot(const Bulb::Vector2& pivot)
{
	_pivot = pivot;

	float width = _size.x * (_pivot.x - 0.5f);
	float height = _size.y * (_pivot.y - 0.5f);

	_localPosition.x = _localPosition.x + width;
	_localPosition.y = _localPosition.y + height;
}

void UITransform::SetAnchor(UIAnchorMode anchorMode)
{
	if (anchorMode == _anchor) return;
	_anchor = anchorMode;

	CalcAnchoredPosition();
}

void UITransform::SetPosition(const Bulb::Vector3& position)
{
	_position = position;
	if (_parent != nullptr) {
		CalcAnchoredPosition();
		// _localPosition = _position - _parent->GetPosition();
	}
	else {
		_localPosition = _position;
	}

	SetDirtyFlag();
}

void UITransform::SetLocalPosition(const Bulb::Vector3& position)
{
	_localPosition = position;

	CalcAnchoredLocalPosition();
	//if (_parent != nullptr) {
	//	CalcAnchoredLocalPosition();
	//	// _position = _parent->GetPosition() + _localPosition;
	//}
	//else {
	//	_position = _localPosition;
	//}

	SetDirtyFlag();
}

void UITransform::SetSize(const Bulb::Vector2& size)
{
	bool hasAbsoluteAxis = _sizeMode != UISizeMode::RelativeBoth;
	if (!hasAbsoluteAxis) {
		Bulb::DebugManager::WarnLog("Transform size is relative on both axes; absolute size values were ignored.");
		return;
	}

	SetDirtyFlag();
	if (_sizeMode != UISizeMode::RelativeX)
		_size.x = size.x;
	if (_sizeMode != UISizeMode::RelativeY)
		_size.y = size.y;
}

void UITransform::SetSizePercentage(const Bulb::Vector2& percentage)
{
	_relativeSize = percentage;

	if (_sizeMode == UISizeMode::Absolute) {
		Bulb::DebugManager::WarnLog("Transform is not stretch mode but you tried to set percentage values.");
		return;
	}

	SetDirtyFlag();
}

void UITransform::SetSizeMode(UISizeMode mode)
{
	if (_sizeMode == mode) return;
	_sizeMode = mode;
	SetDirtyFlag();
}

void UITransform::SetWidth(float width)
{
	if (_sizeMode == UISizeMode::RelativeBoth)
		_sizeMode = UISizeMode::RelativeY;
	else if (_sizeMode == UISizeMode::RelativeX)
		_sizeMode = UISizeMode::Absolute;
	SetDirtyFlag();
	_size.x = width;
}

void UITransform::SetHeight(float height)
{
	if (_sizeMode == UISizeMode::RelativeBoth)
		_sizeMode = UISizeMode::RelativeX;
	else if (_sizeMode == UISizeMode::RelativeY)
		_sizeMode = UISizeMode::Absolute;
	SetDirtyFlag();
	_size.y = height;
}

Bulb::Vector3 UITransform::GetPosition()
{
	if (_isDirty) UpdateTransform();
	float width = _size.x * (0.5f - _pivot.x);
	float height = _size.y * (0.5f - _pivot.y);

	if (_isDynamicPosition) {
		Bulb::Vector4 clipPos(XMVector3Transform(XMLoadFloat3(&_position), XMLoadFloat4x4(&Camera::GetViewProjMatrix())));
		Bulb::Vector2 ndc(clipPos.x / clipPos.w, clipPos.y / clipPos.w);
		D3D12_VIEWPORT viewport = GRAPHIC->GetViewport();
		return { ndc.x * 0.5f * viewport.Width, ndc.y * 0.5f * viewport.Height, _position.z };
	}
	else
		return { _position.x + width, _position.y + height, _position.z };
}

void UITransform::SetParent(shared_ptr<UITransform> parent)
{
	if (_parent == parent) return;
	if (_parent != nullptr) {
		auto& siblings = _parent->_childs;
		siblings.erase(remove(siblings.begin(), siblings.end(), shared_from_this()), siblings.end());
	}

	_parent = parent;

	if (_parent != nullptr) {
		UpdateTransform();
		_parent->AddChild(shared_from_this());
	}
}

void UITransform::AddChild(shared_ptr<UITransform> child)
{
	_childs.push_back(child);
}

bool UITransform::CheckInRect(float x, float y)
{
	float halfWidth = _size.x * 0.5f;
	float halfHeight = _size.y * 0.5f;
	Bulb::Vector3 pos = GetPosition();

	return (x >= pos.x - halfWidth && x <= pos.x + halfWidth) && (y >= pos.y - halfHeight && y <= pos.y + halfHeight);
}

void UITransform::SetDirtyFlag()
{
	_isDirty = true;
	for (auto& child : _childs) {
		child->SetDirtyFlag();
	}
}

void UITransform::CalcAnchoredPosition()
{
	Bulb::Vector3 parentPos = _parent ? _parent->GetPosition() : Bulb::Vector3();
	Bulb::Vector2 parentHalfSize = (_parent ? _parent->GetSize() : Bulb::Vector2{ GRAPHIC->GetViewport().Width, GRAPHIC->GetViewport().Height }) / 2.0f;
	Bulb::Vector2 localPositionOffset(parentPos.x, parentPos.y);

	switch (_anchor) {
	case UIAnchorMode::LeftTop: {
		localPositionOffset.x -= parentHalfSize.x;
		localPositionOffset.y += parentHalfSize.y;
		break;
	}
	case UIAnchorMode::CenterTop: {
		localPositionOffset.y += parentHalfSize.y;
		break;
	}
	case UIAnchorMode::RightTop: {
		localPositionOffset.x += parentHalfSize.x;
		localPositionOffset.y += parentHalfSize.y;
		break;
	}
	case UIAnchorMode::LeftMid: {
		localPositionOffset.x -= parentHalfSize.x;
		break;
	}
	case UIAnchorMode::CenterMid: {
		// Nothing to calc
		break;
	}
	case UIAnchorMode::RightMid: {
		localPositionOffset.x += parentHalfSize.x;
		break;
	}
	case UIAnchorMode::LeftBot: {
		localPositionOffset.x -= parentHalfSize.x;
		localPositionOffset.y -= parentHalfSize.y;
		break;
	}
	case UIAnchorMode::CenterBot: {
		localPositionOffset.y -= parentHalfSize.y;
		break;
	}
	case UIAnchorMode::RightBot: {
		localPositionOffset.x += parentHalfSize.x;
		localPositionOffset.y -= parentHalfSize.y;
		break;
	}
	}

	_localPosition.x = _position.x - localPositionOffset.x;
	_localPosition.y = _position.y - localPositionOffset.y;
	_localPosition.z = _position.z - parentPos.z;
}

void UITransform::CalcAnchoredLocalPosition()
{
	Bulb::Vector3 parentPos = _parent ? _parent->GetPosition() : Bulb::Vector3();
	Bulb::Vector2 parentHalfSize = (_parent ? _parent->GetSize() : Bulb::Vector2{ GRAPHIC->GetViewport().Width, GRAPHIC->GetViewport().Height }) / 2.0f;
	Bulb::Vector2 localPositionOffset(parentPos.x, parentPos.y);

	switch (_anchor) {
	case UIAnchorMode::LeftTop: {
		localPositionOffset.x -= parentHalfSize.x;
		localPositionOffset.y += parentHalfSize.y;
		break;
	}
	case UIAnchorMode::CenterTop: {
		localPositionOffset.y += parentHalfSize.y;
		break;
	}
	case UIAnchorMode::RightTop: {
		localPositionOffset.x += parentHalfSize.x;
		localPositionOffset.y += parentHalfSize.y;
		break;
	}
	case UIAnchorMode::LeftMid: {
		localPositionOffset.x -= parentHalfSize.x;
		break;
	}
	case UIAnchorMode::CenterMid: {
		// Nothing to calc
		break;
	}
	case UIAnchorMode::RightMid: {
		localPositionOffset.x += parentHalfSize.x;
		break;
	}
	case UIAnchorMode::LeftBot: {
		localPositionOffset.x -= parentHalfSize.x;
		localPositionOffset.y -= parentHalfSize.y;
		break;
	}
	case UIAnchorMode::CenterBot: {
		localPositionOffset.y -= parentHalfSize.y;
		break;
	}
	case UIAnchorMode::RightBot: {
		localPositionOffset.x += parentHalfSize.x;
		localPositionOffset.y -= parentHalfSize.y;
		break;
	}
	}

	_position = Bulb::Vector3(
		localPositionOffset.x + _localPosition.x,
		localPositionOffset.y + _localPosition.y,
		parentPos.z + _localPosition.z);
}
