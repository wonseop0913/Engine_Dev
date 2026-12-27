#include "pch.h"
#include "ParticleManager.h"

Bulb::ParticleManager* Bulb::ParticleManager::s_instance = nullptr;

Bulb::ParticleManager::~ParticleManager()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - ParticleManager\n";
#endif

	for (auto pe : _particleEmitters)
		pe.second.reset();
}

Bulb::ParticleManager* Bulb::ParticleManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new ParticleManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::ParticleManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::ParticleManager::Init()
{

}

void Bulb::ParticleManager::Update(ID3D12GraphicsCommandList* cmdList)
{
	cmdList->SetPipelineState(Bulb::RenderManager::GetPSO(PSO_PARTICLE_UPDATE).Get());

	for (auto& emitter : _particleEmitters) {
		emitter.second->Update(cmdList);
	}
}

void Bulb::ParticleManager::Render(ID3D12GraphicsCommandList* cmdList, UINT renderState)
{
	for (auto& emitter : _particleEmitters) {
		emitter.second->Render(cmdList, renderState);
	}
}

void Bulb::ParticleManager::AddParticleEmitter(shared_ptr<ParticleEmitter> particleEmitter)
{
	GetInstance()->_particleEmitters[particleEmitter->GetID()] = particleEmitter;
}

void Bulb::ParticleManager::DeleteParticleEmitter(shared_ptr<ParticleEmitter> particleEmitter)
{
	GetInstance()->_particleEmitters.erase(particleEmitter->GetID());
}
