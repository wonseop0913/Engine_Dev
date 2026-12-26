#pragma once

class Skeleton;

class BULB_API SkinnedMeshRenderer : public MeshRenderer
{ 
	using Super = MeshRenderer;

public:
	SkinnedMeshRenderer();
	virtual ~SkinnedMeshRenderer();

	void Init() override;
	void Render(ID3D12GraphicsCommandList* cmdList, UINT renderState) override;

	void OnDestroy() override;

	void LoadXML(Bulb::XMLElement compElem) override;
	void SaveXML(Bulb::XMLElement compElem) override;

	shared_ptr<Component> Duplicate() override;

	ComponentSnapshot CaptureSnapshot() override;
	void RestoreSnapshot(ComponentSnapshot snapshot) override;

#ifdef BULB_EDITOR
	bool ShowComponentEditorGUI() override;
#endif

public:
	void SetRootBone(const shared_ptr<Transform> rootBone);
	void SetRootBone(Transform* rootBone);
	void SetRootBone(const string rootBoneName) { _rootBoneName = rootBoneName; }
	shared_ptr<Transform> GetRootBone() const { return _rootBone; }

private:
	string _rootBoneName;
	shared_ptr<Transform> _rootBone;
	shared_ptr<Skeleton> _skeleton;
};

