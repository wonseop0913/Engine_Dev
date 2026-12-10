#include "pch.h"
#include "AudioClip.h"

AudioClip::AudioClip(FMOD::Sound* sound) : Resource(ResourceType::AudioClip), _sound(sound)
{
}

void AudioClip::SetMode(SpatialMode spatialMode, LoopMode loopMode)
{
	if (_sound == nullptr)
		return;

	FMOD_MODE mode = spatialMode == SpatialMode::TwoDimensional ? FMOD_2D : FMOD_3D;
	if (loopMode == LoopMode::Loop)
		mode |= FMOD_LOOP_NORMAL;

	_sound->setMode(mode);
}
