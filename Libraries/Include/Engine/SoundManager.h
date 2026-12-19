#pragma once
#include "AudioClip.h"

class BULB_API SoundManager
{
	friend class BulbApplication;

private:
	SoundManager() = default;
	~SoundManager();

public:
	SoundManager(const SoundManager& rhs) = delete;
	SoundManager& operator=(const SoundManager& rhs) = delete;

	static SoundManager* GetInstance();
	static Bulb::ProcessResult Delete();

	void Init();

	void Update(); 

	void StopAllSounds();

	void StopSoundGroup(const string& group);

	shared_ptr<AudioClip> LoadSound(const string& path, bool loop);

	void PlaySound(shared_ptr<AudioClip> sound, FMOD::Channel** channel = nullptr);

	void PlaySound(shared_ptr<AudioClip> sound, FMOD::Channel** channel, const string& group);

	void AddGroup(const string& name, const string& parentGroup = "");

	float GetMasterVolume();

	void SetMasterVolume(float value);

	float GetVolume(const string& group);

	void SetVolume(float value, const string& group);

private:
	static SoundManager* s_instance;

	FMOD::System* _system = nullptr;

	FMOD::ChannelGroup* _masterGroup = nullptr;

	unordered_map<string, FMOD::ChannelGroup*> _channelGroups;
};
