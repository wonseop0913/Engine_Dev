#include "pch.h"
#include "SceneManager.h"

Bulb::SceneManager* Bulb::SceneManager::s_instance = nullptr;

Bulb::SceneManager::~SceneManager()
{
	while (!_objects.empty())
		DeleteGameObject(_objects.back());

#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - SceneManager\n";
#endif
}

Bulb::SceneManager* Bulb::SceneManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new SceneManager();
	return s_instance;
}

shared_ptr<GameObject> Bulb::SceneManager::AddGameObject(shared_ptr<GameObject> obj)
{
	if (obj == nullptr)
		return nullptr;

	auto& objects = GetInstance()->_objects;
	if (find(objects.begin(), objects.end(), obj) != objects.end())
		return nullptr;

	auto handle = GetInstance()->_objectHandles.Register(obj.get());
	if (!handle.IsSet())
		return nullptr;
	obj->_handle = handle;

	obj->primitiveType = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	objects.push_back(obj);
	RenderManager::RegisterRenderObject(obj.get());
	return obj;
}

GameObject* Bulb::SceneManager::Resolve(GameObjectHandle handle)
{
	return GetInstance()->_objectHandles.Resolve(handle);
}

void Bulb::SceneManager::DeleteGameObject(shared_ptr<GameObject> obj)
{
	auto& objects = GetInstance()->_objects;
	if (obj == nullptr || find(objects.begin(), objects.end(), obj) == objects.end())
		return;

	// Keep the entire subtree alive while removing it from the scene and render lists.
	vector<shared_ptr<GameObject>> removed = { obj };
	for (size_t i = 0; i < removed.size(); ++i) {
		for (const auto& child : removed[i]->GetTransform()->GetChilds()) {
			auto* childObject = child->GetGameObject();
			if (childObject == nullptr)
				continue;
			auto it = find_if(objects.begin(), objects.end(),
				[childObject](const shared_ptr<GameObject>& item) { return item.get() == childObject; });
			if (it != objects.end() && find(removed.begin(), removed.end(), *it) == removed.end())
				removed.push_back(*it);
		}
	}

	for (const auto& item : removed) {
		GetInstance()->_objectHandles.Unregister(item->_handle);
		item->_handle = {};
		RenderManager::UnregisterRenderObject(item.get());
	}
	objects.erase(remove_if(objects.begin(), objects.end(),
		[&removed](const shared_ptr<GameObject>& item) {
			return find(removed.begin(), removed.end(), item) != removed.end();
		}), objects.end());

	// Destroy children first so their transforms detach before the parent is destroyed.
	for (auto it = removed.rbegin(); it != removed.rend(); ++it)
		(*it)->OnDestroy();
}

shared_ptr<GameObject> Bulb::SceneManager::GetObject(string objName)
{
	for (const auto& obj : GetObjects())
		if (obj->GetName() == objName)
			return obj;
	return nullptr;
}

shared_ptr<GameObject> Bulb::SceneManager::GetObjectWithTag(string tag)
{
	for (const auto& obj : GetObjects())
		if (obj->GetTag() == tag)
			return obj;
	return nullptr;
}

Bulb::ProcessResult Bulb::SceneManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::SceneManager::Init()
{
	_isInitialized = true;

	if (_queuedScenePath != "") {
		LoadScene(_queuedScenePath);
		_queuedScenePath = "";
	}
}

void Bulb::SceneManager::PreUpdate()
{
	if (_queuedScenePath != "") {
		LoadScene(_queuedScenePath);
		_queuedScenePath = "";
	}
}

void Bulb::SceneManager::LoadScene()
{
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

	ComPtr<IFileOpenDialog> pFileOpen;
	ThrowIfFailed(CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_ALL, IID_PPV_ARGS(&pFileOpen)));

	COMDLG_FILTERSPEC fileTypes[] = {
		{ L"Scene Files (*.xml)", L"*.xml"},
		{ L"All Files (*.*)", L"*.*" }
	};
	pFileOpen->SetFileTypes(ARRAYSIZE(fileTypes), fileTypes);
	HRESULT hr = pFileOpen->Show(GRAPHIC->GetMainWnd());

	if (SUCCEEDED(hr)) {
		ComPtr<IShellItem> pItem;
		ThrowIfFailed(pFileOpen->GetResult(&pItem));

		PWSTR pszFilePath;
		ThrowIfFailed(pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath));

		wstring filePath = pszFilePath;
		CoTaskMemFree(pszFilePath);

		string relPath = filesystem::relative(filePath, filesystem::path(RESOURCE_PATH_SCENE)).string();
		if (relPath.substr(0, 2) == "..") {
			Bulb::DebugManager::ErrorLog("Failed make relative path of target scene! Target scene should located in Resources/Scenes folder!");
		}
		else {
			LoadSceneOnRender(relPath);
			//LoadScene(relPath);
		}
	}

	CoUninitialize();
}

void Bulb::SceneManager::LoadScene(string sceneName, bool isFullPath)
{
	if (!GetInstance()->_isInitialized) {
		GetInstance()->_queuedScenePath = sceneName;
		return;
	}

	string path = isFullPath ? sceneName : RESOURCE_PATH_SCENE + sceneName;

	if (!filesystem::exists(path))
		return;

	if (GetInstance()->_currentScenePath != "") {
		GetInstance()->InitializeScene();
	}

	GetInstance()->_currentSceneName = Utils::GetFileName(sceneName);
	GetInstance()->_currentScenePath = path;

	tinyxml2::XMLDocument doc;
	XMLError e = doc.LoadFile(GetInstance()->_currentScenePath.c_str());
	if (e != XML_SUCCESS)
		return;

	Bulb::PhysicsManager::GetInstance()->Initialize();

	tinyxml2::XMLElement* node = doc.FirstChildElement();
	Bulb::RenderManager::SetIBLFactor(node->FloatAttribute("IBLFactor", 0.3f));

	tinyxml2::XMLElement* skyboxElem = node->FirstChildElement("Skybox");
	if (skyboxElem) {
		const char* skyboxTexPath = skyboxElem->Attribute("Texture");
		if (skyboxTexPath != 0) {
			shared_ptr<Texture> skyboxTex = Bulb::ResourceManager::Get<Texture>(Utils::ToWString(skyboxTexPath));
			if (skyboxTex != nullptr)
				Bulb::RenderManager::SetSkyboxTexture(skyboxTex);
		}
	}

	tinyxml2::XMLElement* objsElem = node->FirstChildElement("GameObjects");
	
	if (objsElem != nullptr) {
		GetInstance()->ReadGameObjectData(objsElem, nullptr);
	}

	TIME->Reset();

#ifdef BULB_EDITOR
	Bulb::EditorManager::SetEditorWindowText(GetInstance()->_currentSceneName);
#endif
}

void Bulb::SceneManager::LoadSceneOnRender(string scenePath)
{
	GetInstance()->_queuedScenePath = scenePath;
}

void Bulb::SceneManager::SaveScene(bool saveAs)
{
	if (!saveAs && !GetInstance()->_currentScenePath.empty() && filesystem::exists(GetInstance()->_currentScenePath)) {
		filesystem::path p(GetInstance()->_currentScenePath);
		SaveScene(GetInstance()->_currentScenePath, p.is_relative());	// 로드된 씬들은 이론적으로 다 상대경로긴 한데 혹시 몰라서 검증부분 넣어둠
		return;
	}

	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

	ComPtr<IFileSaveDialog> pFileSave;
	ThrowIfFailed(CoCreateInstance(CLSID_FileSaveDialog, NULL, CLSCTX_ALL, IID_PPV_ARGS(&pFileSave)));

	// 탐색기 열 때 보이는 기본 폴더 설정하는 부분 구현해야함.
	//pFileSave->SetFolder();
	pFileSave->SetFileName(Utils::ToWString(GetInstance()->_currentSceneName).c_str());
	pFileSave->SetDefaultExtension(L"xml");

	COMDLG_FILTERSPEC fileTypes[] = {
		{ L"Scene Files (*.xml)", L"*.xml"},
	};
	pFileSave->SetFileTypes(ARRAYSIZE(fileTypes), fileTypes);

	DWORD dwFlags;
	pFileSave->GetOptions(&dwFlags);
	pFileSave->SetOptions(dwFlags | FOS_OVERWRITEPROMPT | FOS_PATHMUSTEXIST);

	if (SUCCEEDED(pFileSave->Show(GRAPHIC->GetMainWnd()))) {
		ComPtr<IShellItem> pItem;
		ThrowIfFailed(pFileSave->GetResult(&pItem));

		PWSTR pszFilePath;
		ThrowIfFailed(pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath));

		wstring filePath = pszFilePath;
		CoTaskMemFree(pszFilePath);

		string relPath = filesystem::relative(filePath, filesystem::path(RESOURCE_PATH_SCENE)).string();
		if (relPath.substr(0, 2) == "..") {
			Bulb::DebugManager::ErrorLog("Failed make relative path of target scene! Target directory should located in Resources/Scenes folder!");
		}
		else {
			GetInstance()->_currentSceneName = Utils::GetFileName(relPath);
			SaveScene(relPath);
		}
	}

	CoUninitialize();
}

void Bulb::SceneManager::SaveScene(string scenePath, bool isFullPath)
{
	string path = isFullPath ? scenePath : RESOURCE_PATH_SCENE + scenePath;

	tinyxml2::XMLDocument doc;

	tinyxml2::XMLElement* sceneElem = doc.NewElement("Scene");
	sceneElem->SetAttribute("Name", GetInstance()->_currentSceneName.c_str());
	doc.InsertFirstChild(sceneElem);
	
	sceneElem->SetAttribute("IBLFactor", Bulb::RenderManager::GetIBLFactor());

	tinyxml2::XMLElement* skyboxElem = sceneElem->InsertNewChildElement("Skybox");
	shared_ptr<Texture> skyboxTex = Bulb::RenderManager::GetSkyboxTexture();
	if (skyboxTex != nullptr)
		skyboxElem->SetAttribute("Texture", skyboxTex->GetPath().c_str());

	tinyxml2::XMLElement* objsElem = sceneElem->InsertNewChildElement("GameObjects");
	auto& gameObjects = GetObjects();
	for (auto& go : gameObjects) {
		if (go->GetTransform()->GetDepthLevel() == 0) {
#ifdef BULB_EDITOR
			if (go->GetTag() == "EditorCamera")
				continue;
#endif
			GetInstance()->WriteGameObjectData(objsElem, go);
		}
	}

	doc.SaveFile(path.c_str());
}

void Bulb::SceneManager::InitializeScene()
{
	auto objects = _objects;
	for (const auto& obj : objects) {
#ifdef BULB_EDITOR
		if (obj->GetTag() == "EditorCamera")
			continue;
#endif
		DeleteGameObject(obj);
	}
	Bulb::AnimationManager::GetInstance()->InitializeOnRuntime();
}

void Bulb::SceneManager::ReadGameObjectData(tinyxml2::XMLElement* objsElem, shared_ptr<GameObject> parent)
{
	tinyxml2::XMLElement* objElem = objsElem->FirstChildElement("GameObject");

	while (objElem) {
		shared_ptr<GameObject> go;
		const char* prefabPath = objElem->Attribute("PrefabPath");

		if (prefabPath != 0) {
			go = GameObject::LoadPrefab(prefabPath);
		}
		else {
			go = GameObject::Instantiate();
		}

		const char* name = objElem->Attribute("Name");
		if (name != 0) go->SetName(name);

		const char* psoName = objElem->Attribute("PSO");
		if (psoName != 0) go->SetPSOName(psoName);

		const char* tag = objElem->Attribute("Tag");
		if (tag != 0) go->SetTag(tag);

		// Component
		tinyxml2::XMLElement* componentsElem = objElem->FirstChildElement("Components");
		if (componentsElem != nullptr) {
			tinyxml2::XMLElement* compElem = componentsElem->FirstChildElement("Component");

			while (compElem) {
				string componentType = compElem->Attribute("ComponentType");
				shared_ptr<Component> component = ComponentFactory::Create(componentType);

				component = go->AddComponent(component);
				component->LoadXML(compElem);

				compElem = compElem->NextSiblingElement("Component");
			}
		}

		// Child Objects
		tinyxml2::XMLElement* childsElem = objElem->FirstChildElement("GameObjects");
		if (childsElem != nullptr) {
			ReadGameObjectData(childsElem, go);
		}

		if (parent != nullptr) {
			go->GetTransform()->SetParentOnly(parent->GetTransform());
		}

		objElem = objElem->NextSiblingElement("GameObject");
	}
}

void Bulb::SceneManager::WriteGameObjectData(tinyxml2::XMLElement* objsElem, shared_ptr<GameObject> go)
{
	tinyxml2::XMLElement* objElem = objsElem->InsertNewChildElement("GameObject");

	if (go->IsPrefab()) {
		objElem->SetAttribute("PrefabPath", go->GetPrefabPath().c_str());
	}

	objElem->SetAttribute("Name", go->GetName().c_str());
	objElem->SetAttribute("PSO", go->GetPSOName().c_str());
	objElem->SetAttribute("Tag", go->GetTag().c_str());

	// 프리팹이 아닌 경우 -> 모든 컴포넌트 정보 저장
	// 프리팹인 경우 -> Transform의 정보 변화만 저장
	tinyxml2::XMLElement* compsElem = objElem->InsertNewChildElement("Components");
	if (true) {
		auto& componentsArr = go->GetAllComponents();
		for (auto& componentsVec : componentsArr) {
			for (auto& component : componentsVec) {
				if (component->IsPrefabOriginated())
					continue;

				tinyxml2::XMLElement* compElem = compsElem->InsertNewChildElement("Component");
				component->SaveXML(compElem);
			}
		}

		if (!go->IsPrefab()) {
			auto* transform = go->GetTransform();
			auto& childs = transform->GetChilds();
			if (childs.size() > 0) {
				tinyxml2::XMLElement* childsElem = objElem->InsertNewChildElement("GameObjects");
				for (int i = 0; i < childs.size(); ++i) {
					WriteGameObjectData(childsElem, childs[i]->GetGameObject()->shared_from_this());
				}
			}
		}
	}

	objsElem->InsertEndChild(objElem);
}
