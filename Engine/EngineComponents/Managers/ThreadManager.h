#pragma once

namespace Bulb {
class BULB_API ThreadManager
{
	friend class ::BulbApplication;

private:
	static Bulb::ProcessResult Delete();
	ThreadManager() = default;
	~ThreadManager();

	void Init();
	
public:
	ThreadManager(const ThreadManager& rhs) = delete;
	ThreadManager& operator=(const ThreadManager& rhs) = delete;

	static ThreadManager* GetInstance();

	template<class F, class... Args>
	static auto EnqueueJob(F&& f, Args&&... args) -> future<typename invoke_result<F, Args...>::type>;

	static const vector<bool>& GetThreadActivations() { return GetInstance()->_threadActivations; }

private:
	static ThreadManager* s_instance;

	size_t _numThreads;
	bool _stop = false;

	vector<thread> _threads;
	queue<function<void()>> _jobs;

	mutex _queueMutex;
	condition_variable _condition;
	
	vector<bool> _threadActivations;
};

template<class F, class... Args>
auto ThreadManager::EnqueueJob(F&& f, Args&&... args) -> future<typename invoke_result<F, Args...>::type>
{
	using return_type = typename invoke_result<F, Args...>::type;

	auto task = make_shared<packaged_task<return_type()>>(
		bind(forward<F>(f), forward<Args>(args)...)
	);

	future<return_type> res = task->get_future();
	{
		unique_lock<mutex> lock(GetInstance()->_queueMutex);
		if (GetInstance()->_stop)
			return future<return_type>(); // Ȥ�� ���� ó��

		GetInstance()->_jobs.emplace([task]() { (*task)(); });
	}
	GetInstance()->_condition.notify_one();
	return res;
}


}
