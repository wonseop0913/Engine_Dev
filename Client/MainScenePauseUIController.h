#pragma once
#include "BaseState.h"

class MainScenePauseUIController
{
	friend class MainSceneScript;

	enum class PauseUIState {
		Idle = -1,
		SettingInput,
		SettingSound,
		SettingScreen
	};

private:
	MainScenePauseUIController() = default;
	~MainScenePauseUIController() = default;

	void Init();
	void Update();

	void ActivateUI();

	void OnButtonDownGeneral();

	void OnButtonDownInput();
	void OnButtonDownSound();
	void OnButtonDownScreen();

	void OnButtonHoverGeneral();

	void OnButtonHoverInput();
	void OnButtonHoverSound();
	void OnButtonHoverScreen();

	void SetState(PauseUIState state) {
		if (_currentState == state) return;

		if (state == PauseUIState::Idle)
			_settingBtns[(int)_currentState]->colorDisabled = _btnColorDisabled;
		else
			_settingBtns[(int)state]->colorDisabled = _btnColorHovered;

		_currentState = state;
	}

private:
	PauseUIState _currentState = PauseUIState::Idle;

	shared_ptr<UIFrame>		_pauseUI;
	shared_ptr<UIPanel>		_pauseBackgroundPanel;
	shared_ptr<UIFrame>		_pauseUICategories;
	shared_ptr<UIButton>	_settingBtns[3];
	shared_ptr<UIButton>	_exitBtn;

	Bulb::Color _btnColorDisabled;
	Bulb::Color _btnColorHovered;

	shared_ptr<AudioClip> _asOnHoverButton;
	shared_ptr<AudioClip> _asOnClickButton;

	bool _isAnySettingActivated = false;
};
