#pragma once

namespace Bulb {
class BULB_API EditorManager
{
	friend class ::BulbApplication;
	friend class ::Graphic;

public:

	void Init();
	void Render(ID3D12GraphicsCommandList* cmdList);

public:
	EditorManager(const EditorManager& rhs) = delete;
	EditorManager& operator=(const EditorManager& rhs) = delete;

	static EditorManager* GetInstance();

	static void Play();
	static void Stop();

	static bool IsOnPlay() { return GetInstance()->_isOnPlay; }

	static void SetEditorWindowText(string text);

	static void LoadMeshes();
	static void LoadPrefabs();

	static shared_ptr<EditorCamera> GetEditorCamera() { return GetInstance()->_editorCamera; }

	static const vector<string>& GetPrefabList() { return GetInstance()->_prefabDirectories; }

	static ID3D12Resource* GetOutlineRenderTarget() { return GetInstance()->_outlineRenderTarget.Get(); }

	static D3D12_CPU_DESCRIPTOR_HANDLE GetRTV()  { return GetInstance()->_rtvHandle; }
	static D3D12_GPU_DESCRIPTOR_HANDLE GetSRV()  { return GetInstance()->_srvHandle; }
	static UINT GetSRVIndex()  { return GetInstance()->_srvHeapIndex; }

private:
	EditorManager() = default;
	~EditorManager();

	static Bulb::ProcessResult Delete();
	void BuildSRV();
	void BuildResource();
	void RestoreObjectComponents(shared_ptr<GameObject> go, GameObjectSnapshot objectSnapshot);

public:
	bool isNoneMouseMode = false;

private:
	static EditorManager* s_instance;
	bool _isInitialized = false;

	bool _isOnPlay = false;
	string _currentWindowText;

	shared_ptr<EditorCamera> _editorCamera;

	vector<GameObjectSnapshot> _objectSnapshots;
	vector<ComponentSnapshot> _compSnapshots;

	vector<string> _prefabDirectories;

	ComPtr<ID3D12Resource> _outlineRenderTarget;
	D3D12_CPU_DESCRIPTOR_HANDLE _rtvHandle;
	UINT _rtvHeapIndex = 0;
	D3D12_GPU_DESCRIPTOR_HANDLE _srvHandle;
	UINT _srvHeapIndex = 0;
};


}
