#pragma once
#include "Resource.h"
#include "fmod/fmod.hpp"

class BULB_API AudioClip : public Resource
{
public:
	enum class SpatialMode
	{
		TwoDimensional,
		ThreeDimensional
	};

	enum class LoopMode
	{
		Once,
		Loop
	};

public:
	~AudioClip() = default;

	void SetMode(SpatialMode spatialMode, LoopMode loopMode = LoopMode::Once);

private:
	explicit AudioClip(FMOD::Sound* sound = nullptr);
	friend class Bulb::SoundManager;
	FMOD::Sound* GetSound() const { return _sound; }

	FMOD::Sound* _sound = nullptr;
};
