#pragma once

namespace Bulb {
class BULB_API EngineStatusManager
{
	friend class ::BulbApplication;

private:
	static Bulb::ProcessResult Delete();
	EngineStatusManager() = default;
	~EngineStatusManager() = default;

	void Update();

public:
	EngineStatusManager(const EngineStatusManager& rhs) = delete;
	EngineStatusManager& operator=(const EngineStatusManager& rhs) = delete;

	static EngineStatusManager* GetInstance();

	static void ResetValues() {
		GetInstance()->_frameCount = 0.0f;
		GetInstance()->_maxFrameCount = 0.0f;
		GetInstance()->_minFrameCount = -1.0f;
		GetInstance()->_timeElapsed = 0.0f;
		GetInstance()->_averageFrameCount = 0.0f;
	}

	static float GetFrameCount() { return GetInstance()->_frameCount; }
	static string GetFrameCountString();

	static float GetMaxFrameCount() { return GetInstance()->_maxFrameCount; }
	static string GetMaxFrameCountString();

	static float GetMinFrameCount() { return GetInstance()->_minFrameCount; }
	static string GetMinFrameCountString();

	static float GetAverageFrameCount() { return GetInstance()->_averageFrameCount; }
	static string GetAverageFrameCountString();

private:
	static EngineStatusManager* s_instance;

	int _frameCount = 0;
	int _currentFrameCount = 0;
	float _maxFrameCount = 0.0f;
	float _minFrameCount = -1.0f;
	float _averageFrameCount = 0.0f;
	float _timeElapsed = 0.0f;
};


}
