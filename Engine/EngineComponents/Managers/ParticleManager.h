#pragma once

namespace Bulb {
class BULB_API ParticleManager
{
	friend class ::BulbApplication;
	friend class Bulb::RenderManager;

private:
	static Bulb::ProcessResult Delete();
	ParticleManager() = default;
	~ParticleManager();

	void Init();
	void Update(ID3D12GraphicsCommandList* cmdList);
	void Render(ID3D12GraphicsCommandList* cmdList, UINT renderState);

public:
	ParticleManager(const ParticleManager& rhs) = delete;
	ParticleManager& operator=(const ParticleManager& rhs) = delete;

	static ParticleManager* GetInstance();

	static void AddParticleEmitter(shared_ptr<ParticleEmitter> particleEmitter);
	static void DeleteParticleEmitter(shared_ptr<ParticleEmitter> particleEmitter);

private:
	static ParticleManager* s_instance;

	// map�� ����ϴ°� �ּ����� ����
	unordered_map<int, shared_ptr<ParticleEmitter>> _particleEmitters;
};


}
