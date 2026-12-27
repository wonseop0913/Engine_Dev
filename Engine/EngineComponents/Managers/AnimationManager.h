#pragma once

class Animator;

namespace Bulb {
class BULB_API AnimationManager
{
	friend class ::BulbApplication;

private:
	static Bulb::ProcessResult Delete();
	AnimationManager() = default;
	~AnimationManager();

	void Update();

public:
	AnimationManager(const AnimationManager& rhs) = delete;
	AnimationManager& operator=(const AnimationManager& rhs) = delete;

	static AnimationManager* GetInstance();

	static void AddAnimator(shared_ptr<Animator> animator) { GetInstance()->_animators.push_back(animator); }
	static void DeleteAnimator(shared_ptr<Animator> animator);

	void InitializeOnRuntime();

private:
	static AnimationManager* s_instance;

	vector<shared_ptr<Animator>> _animators;

	// 멀티스레드용
	vector<future<void>> _futures;
};


}
