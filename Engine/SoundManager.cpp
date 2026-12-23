#include "pch.h"
#include "SoundManager.h"

Bulb::SoundManager* Bulb::SoundManager::s_instance = nullptr;

Bulb::SoundManager::~SoundManager()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - SoundManager\n";
#endif

	_system->release();
}

Bulb::SoundManager* Bulb::SoundManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new SoundManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::SoundManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::SoundManager::Init()
{
	FMOD::System_Create(&_system);
	_system->init(512, FMOD_INIT_NORMAL, 0);
	_system->set3DSettings(1.0f, 1.0f, 1.0f);

	_system->getMasterChannelGroup(&_masterGroup);
}

void Bulb::SoundManager::Update()
{
	shared_ptr<Transform> cameraTransform = Camera::GetCurrentCamera()->GetTransform();
	Bulb::Vector3 listenerPos = cameraTransform->GetPosition();
	Bulb::Vector3 listenerForward = cameraTransform->GetLook();
	Bulb::Vector3 listenerUp = cameraTransform->GetUp();

	FMOD_VECTOR fListenerPos = { listenerPos.x, listenerPos.y, listenerPos.z };
	FMOD_VECTOR fListenerVel = { 0, 0, 0 };
	FMOD_VECTOR fListenerForward = { listenerForward.x, listenerForward.y, listenerForward.z };
	FMOD_VECTOR fListenerUp = { listenerUp.x, listenerUp.y, listenerUp.z };

	_system->set3DListenerAttributes(0, &fListenerPos, &fListenerVel, &fListenerForward, &fListenerUp);
	_system->update();
}

void Bulb::SoundManager::StopAllSounds()
{
	GetInstance()->_masterGroup->stop();
}

void Bulb::SoundManager::StopSoundGroup(const string& group)
{
	GetInstance()->_channelGroups[group]->stop();
}

shared_ptr<AudioClip> Bulb::SoundManager::LoadSound(const string& path, bool loop)
{
	shared_ptr<AudioClip> audioClip = Bulb::ResourceManager::Get<AudioClip>(Utils::ToWString(path));
	if (audioClip != nullptr) {
		audioClip->SetMode(loop ? AudioClip::SpatialMode::TwoDimensional : AudioClip::SpatialMode::ThreeDimensional,
			loop ? AudioClip::LoopMode::Loop : AudioClip::LoopMode::Once);
		return audioClip;
	}

	string fullPath = "../Resources/" + path;
	if (!filesystem::exists(fullPath)) return nullptr;

	FMOD_MODE mode = FMOD_3D;
	if (loop) mode = FMOD_LOOP_NORMAL;

	FMOD::Sound* sound = nullptr;
	FMOD_RESULT result = GetInstance()->_system->createSound(fullPath.c_str(), mode, 0, &sound);
	if (result != FMOD_OK || sound == nullptr)
		return nullptr;

	audioClip = shared_ptr<AudioClip>(new AudioClip(sound));
	audioClip->SetName(path);
	audioClip->SetPath(path);
	audioClip->SetMode(loop ? AudioClip::SpatialMode::TwoDimensional : AudioClip::SpatialMode::ThreeDimensional,
		loop ? AudioClip::LoopMode::Loop : AudioClip::LoopMode::Once);
	Bulb::ResourceManager::Add<AudioClip>(audioClip->GetPathW(), audioClip);
	return audioClip;
}

void Bulb::SoundManager::PlaySound(shared_ptr<AudioClip> sound, FMOD::Channel** channel)
{
	if (sound != nullptr)
		GetInstance()->_system->playSound(sound->GetSound(), GetInstance()->_masterGroup, false, channel);
}

void Bulb::SoundManager::PlaySound(shared_ptr<AudioClip> sound, FMOD::Channel** channel, const string& group)
{
	if (sound == nullptr)
		return;

	if (!GetInstance()->_channelGroups.contains(group)) {
		Bulb::DebugManager::ErrorLog("[SoundManager] No group exits named " + group);
		return;
	}

	GetInstance()->_system->playSound(sound->GetSound(), GetInstance()->_channelGroups[group], false, channel);
}

void Bulb::SoundManager::AddGroup(const string& name, const string& parentGroup)
{
	if (GetInstance()->_channelGroups.contains(name)) return;

	FMOD::ChannelGroup* channelGroup;
	GetInstance()->_system->createChannelGroup(name.c_str(), &channelGroup);
	GetInstance()->_channelGroups[name] = channelGroup;

	if (GetInstance()->_channelGroups.contains(parentGroup))
		GetInstance()->_channelGroups[parentGroup]->addGroup(channelGroup);
	else
		GetInstance()->_masterGroup->addGroup(channelGroup);
}

float Bulb::SoundManager::GetMasterVolume()
{
	float volume;
	GetInstance()->_masterGroup->getVolume(&volume);
	return volume;
}

void Bulb::SoundManager::SetMasterVolume(float value)
{
	GetInstance()->_masterGroup->setVolume(value);
}

float Bulb::SoundManager::GetVolume(const string& group)
{
	float volume;
	GetInstance()->_channelGroups[group]->getVolume(&volume);
	return volume;
}

void Bulb::SoundManager::SetVolume(float value, const string& group)
{
	GetInstance()->_channelGroups[group]->setVolume(value);
}
