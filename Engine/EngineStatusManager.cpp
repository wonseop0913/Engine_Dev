#include "pch.h"
#include "EngineStatusManager.h"

Bulb::EngineStatusManager* Bulb::EngineStatusManager::s_instance = nullptr;

Bulb::EngineStatusManager* Bulb::EngineStatusManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new EngineStatusManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::EngineStatusManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::EngineStatusManager::Update()
{
	_frameCount += 1;
	if (TIME->TotalTime() - _timeElapsed >= 1.0f)
	{
		//_frameCount = round(1.0f / TIME->DeltaTime() * 10.0f) * 0.1f;
		_currentFrameCount = _frameCount;

		if (_timeElapsed > 0.0f)
		{
			_averageFrameCount = (_averageFrameCount * _timeElapsed + _frameCount) / (_timeElapsed + 1.0f);
		}
		else
		{
			_averageFrameCount = _frameCount;
		}

		_timeElapsed += 1.0f;
		_frameCount = 0;
	}
}

string Bulb::EngineStatusManager::GetFrameCountString()
{
	return to_string(GetInstance()->_currentFrameCount);
}

string Bulb::EngineStatusManager::GetMaxFrameCountString()
{
	stringstream ss;
	ss << fixed << setprecision(1) << GetInstance()->_maxFrameCount;

	return ss.str();
}

string Bulb::EngineStatusManager::GetMinFrameCountString()
{
	stringstream ss;
	ss << fixed << setprecision(1) << GetInstance()->_minFrameCount;

	return ss.str();
}

string Bulb::EngineStatusManager::GetAverageFrameCountString()
{
	stringstream ss;
	float value = round(GetInstance()->_averageFrameCount * 10.0f) * 0.1f;
	ss << fixed << setprecision(1) << value;

	return ss.str();
}
