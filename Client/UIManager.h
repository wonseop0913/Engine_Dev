#pragma once

namespace Client
{
	class UIManager
	{
	public:
		UIManager() = default;
		~UIManager() = default;

		UIManager(const UIManager& rhs) = delete;
		UIManager& operator=(const UIManager& rhs) = delete;

		void Update();

	public:
		void AddUI(shared_ptr<UIElement> ui);
		void PopUI();

		bool IsAnyUIActive() { return _elements.size() > 0; }

		void BlockPopUI(bool flag) { _blockPopUI = flag; }

		Event<> pauseUIEvent;

	private:
		vector<shared_ptr<UIElement>> _elements;
		bool _blockPopUI = false;
	};
}
