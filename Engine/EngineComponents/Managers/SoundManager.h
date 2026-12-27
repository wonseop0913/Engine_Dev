#pragma once
#include "AudioClip.h"

namespace Bulb {
class BULB_API SoundManager
{
	friend class ::BulbApplication;

private:
	static Bulb::ProcessResult Delete();
	SoundManager() = default;
	~SoundManager();

public:
	SoundManager(const SoundManager& rhs) = delete;
	SoundManager& operator=(const SoundManager& rhs) = delete;

	static SoundManager* GetInstance();

	void Init();

	void Update(); 

	static void StopAllSounds();

	static void StopSoundGroup(const string& group);

	static shared_ptr<AudioClip> LoadSound(const string& path, bool loop);

	static void PlaySound(shared_ptr<AudioClip> sound, FMOD::Channel** channel = nullptr);

	static void PlaySound(shared_ptr<AudioClip> sound, FMOD::Channel** channel, const string& group);

	static void AddGroup(const string& name, const string& parentGroup = "");

	static float GetMasterVolume();

	static void SetMasterVolume(float value);

	static float GetVolume(const string& group);

	static void SetVolume(float value, const string& group);

private:
	static SoundManager* s_instance;

	FMOD::System* _system = nullptr;

	FMOD::ChannelGroup* _masterGroup = nullptr;

	unordered_map<string, FMOD::ChannelGroup*> _channelGroups;
};

}
