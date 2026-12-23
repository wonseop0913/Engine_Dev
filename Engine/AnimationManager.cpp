#include "pch.h"
#include "AnimationManager.h"

Bulb::AnimationManager* Bulb::AnimationManager::s_instance = nullptr;

Bulb::AnimationManager::~AnimationManager()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - AnimationManager\n";
#endif

	for (shared_ptr<Animator> a : _animators)
		a.reset();
}

Bulb::AnimationManager* Bulb::AnimationManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new AnimationManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::AnimationManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::AnimationManager::Update()
{
	_futures.clear();

	for (auto& animator : _animators) {
		if (!animator->GetGameObject()->IsActive()) continue;
		_futures.push_back(Bulb::ThreadManager::EnqueueJob([animator] { animator->Update(); }));
	}

	for (auto& f : _futures)
		f.get();
}

void Bulb::AnimationManager::DeleteAnimator(shared_ptr<Animator> animator)
{
	for (int i = 0; i < GetInstance()->_animators.size(); ++i) {
		if (GetInstance()->_animators[i] == animator) {
			GetInstance()->_animators.erase(GetInstance()->_animators.begin() + i);
			break;
		}
	}
}

void Bulb::AnimationManager::InitializeOnRuntime()
{
	_animators.clear();
}
