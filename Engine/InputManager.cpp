#include "pch.h"
#include "InputManager.h"

Bulb::InputManager* Bulb::InputManager::s_instance = nullptr;

Bulb::InputManager* Bulb::InputManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new InputManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::InputManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::InputManager::Init()
{
	auto _keyValues = magic_enum::enum_values<KeyValue>();
	for (auto& keyValue : _keyValues)
	{
		auto keyEnum = magic_enum::enum_cast<KeyValue>(keyValue);
		_keyStates[keyEnum.value()] = KeyState::Idle;
	}
}

void Bulb::InputManager::Update()
{
	MouseButtonUpdate();

	if (!_isMouseMoving)
	{
		_mouseDelta = Bulb::Vector2(0.0f, 0.0f);
	}

	auto _keyValues = magic_enum::enum_values<KeyValue>();
	for (auto& keyValue : _keyValues)
	{
		auto keyEnum = magic_enum::enum_cast<KeyValue>(keyValue);
		if (GetAsyncKeyState(keyValue) & 0x8000)
		{
			if (_keyStates[keyEnum.value()] == KeyState::Idle)
				_keyStates[keyEnum.value()] = KeyState::Down;
			else if (_keyStates[keyEnum.value()] == KeyState::Down)
				_keyStates[keyEnum.value()] = KeyState::Press;
		}
		else
		{
			if (_keyStates[keyEnum.value()] == KeyState::Down || 
				_keyStates[keyEnum.value()] == KeyState::Press)
				_keyStates[keyEnum.value()] = KeyState::Up;
			else
				_keyStates[keyEnum.value()] = KeyState::Idle;
		}
	}

	_isMouseMoving = false;
}

bool Bulb::InputManager::IsKeyDown(KeyValue key)
{
#ifdef BULB_EDITOR
	if (ImGui::GetIO().WantCaptureKeyboard) return false;
#endif

	return GetInstance()->_keyStates[key] == KeyState::Down;
}

bool Bulb::InputManager::IsKeyPress(KeyValue key)
{
#ifdef BULB_EDITOR
	if (ImGui::GetIO().WantCaptureKeyboard) return false;
#endif

	return GetInstance()->_keyStates[key] == KeyState::Press;
}

Bulb::Vector2 Bulb::InputManager::GetMouseDeltaNormalized()
{
	auto viewport = GRAPHIC->GetViewport();
	return { GetInstance()->_mouseDelta.x / viewport.Width * 2.0f, GetInstance()->_mouseDelta.y / viewport.Height * 2.0f};
}

void Bulb::InputManager::OnMouseClick(USHORT buttonFlags)
{
	if (buttonFlags & RI_MOUSE_LEFT_BUTTON_DOWN)
	{
		GetInstance()->_mouseStates.LeftButton = KeyState::Down;
	}
	else if (buttonFlags & RI_MOUSE_LEFT_BUTTON_UP)
	{
		GetInstance()->_mouseStates.LeftButton = KeyState::Up;
	}

	if (buttonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN)
	{
		GetInstance()->_mouseStates.RightButton = KeyState::Down;
	}
	else if (buttonFlags & RI_MOUSE_RIGHT_BUTTON_UP)
	{
		GetInstance()->_mouseStates.RightButton = KeyState::Up;
	}
}

void Bulb::InputManager::OnMouseMove(int x, int y)
{
#ifdef BULB_EDITOR
	if (ImGui::GetIO().WantCaptureMouse) return;
#endif

	GetInstance()->_isMouseMoving = true;
	GetInstance()->_mouseDelta = Bulb::Vector2((float)x, (float)y);

	HWND mainWnd = GRAPHIC->GetMainWnd();

	if (GetInstance()->_isMouseCenterFixed) {
		static RECT rect;
		GetClientRect(mainWnd, &rect);

		static POINT center;
		center = { (rect.right - rect.left) / 2, (rect.bottom - rect.top) / 2 };
		ClientToScreen(mainWnd, &center);
		GetInstance()->_mousePosition = center;
		SetCursorPos(center.x, center.y);
	}
	else {
		GetCursorPos(&GetInstance()->_mousePosition);
		ScreenToClient(mainWnd, &GetInstance()->_mousePosition);
	}
}

void Bulb::InputManager::MouseButtonUpdate()
{
	if (_mouseStates.LeftButton == KeyState::Down)
	{
		if (_mouseStates.IsLeftButtonLazyUpdate)
		{
			_mouseStates.IsLeftButtonLazyUpdate = false;
			_mouseStates.LeftButton = KeyState::Press;
		}
		else
		{
			_mouseStates.IsLeftButtonLazyUpdate = true;
		}
	}

	if (_mouseStates.LeftButton == KeyState::Up)
	{
		if (_mouseStates.IsLeftButtonLazyUpdate)
		{
			_mouseStates.IsLeftButtonLazyUpdate = false;
			_mouseStates.LeftButton = KeyState::Idle;
		}
		else
		{
			_mouseStates.IsLeftButtonLazyUpdate = true;
		}
	}

	if (_mouseStates.RightButton == KeyState::Down)
	{
		if (_mouseStates.IsRightButtonLazyUpdate)
		{
			_mouseStates.IsRightButtonLazyUpdate = false;
			_mouseStates.RightButton = KeyState::Press;
		}
		else
		{
			_mouseStates.IsRightButtonLazyUpdate = true;
		}
	}

	if (_mouseStates.RightButton == KeyState::Up)
	{
		if (_mouseStates.IsRightButtonLazyUpdate)
		{
			_mouseStates.IsRightButtonLazyUpdate = false;
			_mouseStates.RightButton = KeyState::Idle;
		}
		else
		{
			_mouseStates.IsRightButtonLazyUpdate = true;
		}
	}
}
