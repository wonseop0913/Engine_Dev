#pragma once

#define DEFAULT_UI_COUNT 200

namespace Bulb {
class BULB_API UIManager
{
	friend class ::BulbApplication;
	friend class Bulb::RenderManager;

public:

	void Init();
	void Update();
	void Render(ID3D12GraphicsCommandList* cmdList);

public:
	UIManager(const UIManager& rhs) = delete;
	UIManager& operator=(const UIManager& rhs) = delete;

	static UIManager* GetInstance();

	void Initialize();
	void OnResolutionUpdate();
	// Reads a <UIs> collection (or a single <UI>) with nested child <UIs> collections.
	static void ReadUIData(const string& dataPath);

	template<typename T>
	static shared_ptr<T> CreateUI(string name = "");

	static UINT GetUIBufferSRVIndex() { return GetInstance()->_uploadBufferSrvIndex; }

	static void AddUI(const shared_ptr<UIElement>& ui);
	static void DeleteUI(const shared_ptr<UIElement>& ui);
	static shared_ptr<UIElement> GetUI(const string& id);

	static Bulb::Vector2 GetUIResolution() { return GetInstance()->_uiResolution; }

private:
	UIManager() = default;
	~UIManager();

	static Bulb::ProcessResult Delete();
	void CreateBuffer();

	void ReadUIData(tinyxml2::XMLElement* uisElem);
	void ReadUIElements(tinyxml2::XMLElement* uisElem, const shared_ptr<UIElement>& parent);
	void ReadUIElementData(tinyxml2::XMLElement* uiElem, const shared_ptr<UIElement>& parent);
	void RegisterUIID(const shared_ptr<UIElement>& ui);

private:
	static UIManager* s_instance;

	Bulb::Vector2 _uiResolution = { 1920.0f, 1080.0f };

	shared_ptr<Mesh> _quadMesh;
	shared_ptr<UIElement> _prevHoveredUI;
	shared_ptr<UIElement> _hoveredUI;
	shared_ptr<UIElement> _pressedUI;

	vector<shared_ptr<UIElement>> _elements;
	vector<shared_ptr<UIElement>> _orderedElements;
	unordered_map<string, shared_ptr<UIElement>> _elementsMap;
	vector<shared_ptr<UIRenderable>> _renderables;
	vector<UIInstanceConstants> _uiConstants;

	unique_ptr<UploadBuffer<UIInstanceConstants>> _uploadBuffer = nullptr;
	UINT _uploadBufferSrvIndex = -1;

};

template<typename T>
shared_ptr<T> UIManager::CreateUI(string name)
{
	if (!is_base_of_v<UIElement, T>) {
		Bulb::DebugManager::ErrorLog("[UIManager] - Incorrect UI class!");
		return nullptr;
	}

	shared_ptr<T> element = make_shared<T>();
	element->_transform = make_shared<UITransform>(element);
	element->Init();
	AddUI(element);

	return element;
}

}
