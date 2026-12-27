#pragma once

class UIElement;

//enum class BULB_API UIPositionMode {
//	Absolute,
//	Relative,
//	Dynamic
//};

enum class BULB_API UIAnchorMode {
	LeftTop, CenterTop,	RightTop,
	LeftMid, CenterMid, RightMid,
	LeftBot, CenterBot, RightBot
};

enum class BULB_API UISizeMode {
	Absolute,
	RelativeX,
	RelativeY,
	RelativeBoth
};

class BULB_API UITransform : public enable_shared_from_this<UITransform>
{
	friend class UITransform;
public:
	UITransform(shared_ptr<UIElement> element);
	~UITransform();

public:
	void UpdateTransform();
	void OnResolutionUpdate();
	void LoadXML(XMLElement* uiElem);

	void SetPivot(const Bulb::Vector2& pivot);
	void SetAnchor(UIAnchorMode anchorMode);
	void SetPosition(const Bulb::Vector3& position);
	void SetLocalPosition(const Bulb::Vector3& position);
	void SetSizeMode(UISizeMode mode);
	UISizeMode GetSizeMode() const { return _sizeMode; }
	void SetSize(const Bulb::Vector2& size);
	void SetSizePercentage(const Bulb::Vector2& percentage);
	void SetWidth(float width);
	void SetHeight(float height);
	void SetDynamicPosition(bool value) { _isDynamicPosition = value; }

	Bulb::Vector2 GetPivot() { return _pivot; }
	Bulb::Vector3 GetPosition();
	Bulb::Vector3 GetLocalPosition() {
		if (_isDirty) UpdateTransform();
		return _localPosition; 
	}
	Bulb::Vector2 GetSize() {
		if (_isDirty) UpdateTransform();
		return _size;
	}
	float GetWidth() {
		if (_isDirty) UpdateTransform();
		return _size.x;
	}
	float GetHeight() {
		if (_isDirty) UpdateTransform();
		return _size.y;
	}
	bool IsDynamicPosition() { return _isDynamicPosition; }

	void SetParent(shared_ptr<UITransform> parent);
	void AddChild(shared_ptr<UITransform> child);

	const vector<shared_ptr<UITransform>>& GetChilds() { return _childs; }
	shared_ptr<UITransform> GetParent() { return _parent; }

	shared_ptr<UIElement> GetUIElement() { return _element.lock(); }

	bool IsDirty() { return _isDirty; }

	bool CheckInRect(float x, float y);

private:
	void SetDirtyFlag();
	void CalcAnchoredPosition();
	void CalcAnchoredLocalPosition();

private:
	bool _isDirty = true;

	Bulb::Vector2 _pivot = { 0.5f, 0.5f };
	UIAnchorMode _anchor = UIAnchorMode::CenterMid;

	// UIPositionMode _positionMode = UIPositionMode::Absolute;
	bool _isDynamicPosition = false;
	Bulb::Vector3 _position = { 0.0f, 0.0f, 0.0f };
	Bulb::Vector3 _localPosition = { 0.0f, 0.0f, 0.0f };
	UISizeMode _sizeMode = UISizeMode::Absolute;
	Bulb::Vector2 _relativeSize = { 1.0f, 1.0f };
	Bulb::Vector2 _size = { 100.0f, 100.0f };
	shared_ptr<UITransform> _parent = nullptr;
	vector<shared_ptr<UITransform>> _childs;

	weak_ptr<UIElement> _element;
};

