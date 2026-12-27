#include "pch.h"
#include "EditorGUIManager.h"

#pragma region static fields

Bulb::EditorGUIManager* Bulb::EditorGUIManager::s_instance = nullptr;

DescriptorHeapAllocator Bulb::EditorGUIManager::_srvHeapDescAllocator;

#pragma endregion

Bulb::EditorGUIManager::~EditorGUIManager()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - EngineGUIManager\n";
#endif

	// 공식 문서에서는 소멸자에 아래 함수들을 호출하라고 되있는데 이상하게 호출하면 크래시가 뜰 때가 많음
	// 일단 주석처리로 해결
	//ImGui_ImplDX12_Shutdown();
	//ImGui_ImplWin32_Shutdown();
	//ImGui::DestroyContext();
}

Bulb::EditorGUIManager* Bulb::EditorGUIManager::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new Bulb::EditorGUIManager();
	return s_instance;
}

Bulb::ProcessResult Bulb::EditorGUIManager::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

void Bulb::EditorGUIManager::Init()
{
	_srvHeapDescAllocator.Create(GRAPHIC->GetDevice(), GRAPHIC->GetSRVHeap().Get());
	_srvHeapDescAllocator.HeapStartCpu = CD3DX12_CPU_DESCRIPTOR_HANDLE(
		GRAPHIC->GetSRVHeap()->GetCPUDescriptorHandleForHeapStart(),
		DEFAULT_NUM_SRVDESCRIPTORS - 1,
		GRAPHIC->GetCBVSRVDescriptorSize()
	);
	_srvHeapDescAllocator.HeapStartGpu = CD3DX12_GPU_DESCRIPTOR_HANDLE(
		GRAPHIC->GetSRVHeap()->GetGPUDescriptorHandleForHeapStart(),
		DEFAULT_NUM_SRVDESCRIPTORS - 1,
		GRAPHIC->GetCBVSRVDescriptorSize()
	);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

	ImGui_ImplWin32_Init(GRAPHIC->GetMainWnd());

	ImGui_ImplDX12_InitInfo init_info = {};
	init_info.Device = GRAPHIC->GetDevice();
	init_info.CommandQueue = GRAPHIC->GetCommandQueue();
	init_info.NumFramesInFlight = Bulb::RenderManager::GetNumFrameResources();
	init_info.RTVFormat = GRAPHIC->GetBackBufferFormat();

	init_info.SrvDescriptorHeap = GRAPHIC->GetSRVHeap().Get();
	init_info.SrvDescriptorAllocFn = [](
		ImGui_ImplDX12_InitInfo*,
		D3D12_CPU_DESCRIPTOR_HANDLE* out_cpu_handle,
		D3D12_GPU_DESCRIPTOR_HANDLE* out_gpu_handle) {
			return _srvHeapDescAllocator.Alloc(out_cpu_handle, out_gpu_handle);
		};
	init_info.SrvDescriptorFreeFn = [](
		ImGui_ImplDX12_InitInfo*,
		D3D12_CPU_DESCRIPTOR_HANDLE cpu_handle,
		D3D12_GPU_DESCRIPTOR_HANDLE gpu_handle) {
			return _srvHeapDescAllocator.Free(cpu_handle, gpu_handle);
		};

	ImGui_ImplDX12_Init(&init_info);

	_guiToggleValues[TOGGLEVALUE_GUI_DEMOWINDOW] = false;
	_guiToggleValues[TOGGLEVALUE_GUI_PREFERENCES] = false;
	_guiToggleValues[TOGGLEVALUE_GUI_CONSOLE] = false;
	_guiToggleValues[TOGGLEVALUE_GUI_ENGINESTATUS] = true;
	_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY] = true;
	_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR] = true;
	_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR] = false;
	_guiToggleValues[TOGGLEVALUE_GUI_DEBUGSETTINGS] = false; 
}

void Bulb::EditorGUIManager::Update()
{
	ToggleWindows();
	DrawGizmo();
}

void Bulb::EditorGUIManager::Render(ID3D12GraphicsCommandList* cmdList)
{
	ImGui_ImplDX12_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	{
		if (Bulb::EditorManager::IsOnPlay()) {
			ImGui::PushStyleColor(ImGuiCol_WindowBg, { 0, 0.2f, 0, 1 });
			_isEditorColorChangedOnPlay = true;
		}

		ShowMainMenuBar();

		if (_guiToggleValues[TOGGLEVALUE_GUI_DEMOWINDOW])
			ImGui::ShowDemoWindow();

		if (_guiToggleValues[TOGGLEVALUE_GUI_CONSOLE])
			ShowConsole();
		if (_guiToggleValues[TOGGLEVALUE_GUI_ENGINESTATUS])
			ShowEngineStatus();
		if (_guiToggleValues[TOGGLEVALUE_GUI_DEBUGSETTINGS])
			ShowDebugSettings();

		ShowHierarchyView();
		ShowInspectorView();
		ShowResourceDirectory();

		if (_isEditorColorChangedOnPlay) {
			ImGui::PopStyleColor();
			_isEditorColorChangedOnPlay = false;
		}
	}

	ImGui::Render();
	ImGui_ImplDX12_RenderDrawData(ImGui::GetDrawData(), cmdList);
}

void Bulb::EditorGUIManager::ShowEngineStatus()
{
	ImGuiWindowFlags windowFlags = 
		ImGuiWindowFlags_NoMove | 
		ImGuiWindowFlags_AlwaysAutoResize | 
		ImGuiWindowFlags_NoSavedSettings | 
		ImGuiWindowFlags_NoFocusOnAppearing | 
		ImGuiWindowFlags_NoDecoration | 
		ImGuiWindowFlags_NoInputs;

	const int padding = 10;
	ImVec2 windowPos = ImVec2(0 + padding, 0 + padding + 18.0f);
	ImVec2 windowPivot = ImVec2(0.0f, 0.0f);

	ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always, windowPivot);
	ImGui::SetNextWindowBgAlpha(0.35f);

	if (ImGui::Begin("Engine Status", &_guiToggleValues[TOGGLEVALUE_GUI_ENGINESTATUS], windowFlags))
	{
		ImGui::Text("FPS: %s", Bulb::EngineStatusManager::GetFrameCountString().c_str());
		ImGui::Text("AVG: %s", Bulb::EngineStatusManager::GetAverageFrameCountString().c_str());
	}
	ImGui::End();
}

void Bulb::EditorGUIManager::ShowDebugSettings()
{
	ImGuiWindowFlags windowFlags =
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoSavedSettings;

	ImGuiViewport* mainViewport = ImGui::GetMainViewport();
	ImVec2 windowPos = ImVec2(mainViewport->Size.x / 2.0f, mainViewport->Size.y / 2.0f);
	ImVec2 windowPivot = ImVec2(0.5f, 0.5f);
	ImVec2 windowSize = ImVec2(480, 300);

	ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always, windowPivot);
	ImGui::SetNextWindowBgAlpha(0.60f);
	ImGui::SetNextWindowSize(windowSize);

	if (ImGui::Begin("Engine Settings", &_guiToggleValues[TOGGLEVALUE_GUI_DEBUGSETTINGS], windowFlags))
	{
		bool isPysicsDebugRenderEnabled = Bulb::DebugManager::IsPhysicsDebugRenderEnabled();
		if (ImGui::Checkbox("Pysics Debug Render", &isPysicsDebugRenderEnabled))
			Bulb::DebugManager::SetPhysicsDebugRenderEnabled(isPysicsDebugRenderEnabled);
	}
	ImGui::End();
}

void Bulb::EditorGUIManager::ShowHierarchyView()
{
	ImGuiWindowFlags windowFlags =
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing |
		ImGuiWindowFlags_HorizontalScrollbar;

	ImGuiViewport* mainViewport = ImGui::GetMainViewport();

	ImVec2 windowPos = ImVec2(mainViewport->Size.x - WIDTH_GUI_INSPECTOR, 18.0f);
	ImVec2 windowPivot = ImVec2(1.0f, 0.0f);
	ImVec2 windowSize = ImVec2(WIDTH_GUI_HIERARCHY, mainViewport->Size.y * 0.6f);

	ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always, windowPivot);
	ImGui::SetNextWindowBgAlpha(0.35f);
	ImGui::SetNextWindowSize(windowSize);

	ImGui::SetNextWindowCollapsed(!_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY]);

	if (ImGui::Begin("Hierarchy View", nullptr, windowFlags))
	{
		if (ImGui::IsWindowHovered()) {
			if (ImGui::IsMouseClicked(0)) {
				if (_selectedObj != nullptr) {
					_selectedObj = nullptr;
				}
			}
			if (ImGui::IsMouseClicked(1)) {
				ImGui::OpenPopup("hierarchy_funcs");
			}
		}

		if (ImGui::BeginPopup("hierarchy_funcs")) {
			if (ImGui::Selectable("Create Object")) {
				_selectedObj = GameObject::Instantiate();
			}
			if (ImGui::BeginMenu("Instantiate Prefab")) {
				vector<string> prefabDirectories = Bulb::EditorManager::GetPrefabList();
				for (string& prefabDir : prefabDirectories) {
					if (ImGui::MenuItem(prefabDir.c_str())) {
						GameObject::LoadPrefab(prefabDir);
						break;
					}
				}
				ImGui::EndMenu();
			}
			ImGui::EndPopup();
		}

		_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY] = true;

		auto& objects = Bulb::RenderManager::GetObjects();
		for (int i = 0; i < objects.size(); ++i) {
			if (objects[i]->_tag == "EditorCamera" || objects[i]->GetTransform()->GetDepthLevel() > 0)
				continue;

			HierarchyObjectRecursion(objects[i]->GetTransform());
		}
	}
	else if (_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY]) {
		_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY] = false;
	}
	ImGui::End();
}

void Bulb::EditorGUIManager::ShowInspectorView()
{
	ImGuiWindowFlags windowFlags =
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing;

	ImGuiViewport* mainViewport = ImGui::GetMainViewport();

	ImVec2 windowPos = ImVec2(mainViewport->Size.x, 18.0f);
	ImVec2 windowPivot = ImVec2(1.0f, 0.0f);
	ImVec2 windowSize = ImVec2(WIDTH_GUI_INSPECTOR, mainViewport->Size.y * 0.6f);

	ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always, windowPivot);
	ImGui::SetNextWindowBgAlpha(0.35f);
	ImGui::SetNextWindowSize(windowSize);

	ImGui::SetNextWindowCollapsed(!_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR]);
	if (ImGui::Begin("Inspector View", nullptr, windowFlags)) {

		_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR] = true;
		if (_selectedObj == nullptr) {
			ImGui::Text("No GameObject Selected");
		}
		else {
			bool isActive = _selectedObj->IsActive();
			if (ImGui::Checkbox("Active", &isActive)) {
				_selectedObj->SetActive(isActive);
			}

			string name = _selectedObj->GetName();
			if (ImGui::InputText("ObjName", &name, ImGuiInputTextFlags_EnterReturnsTrue)) {
				_selectedObj->SetName(name);
			}
			ImGui::Text(("PSO: " + _selectedObj->GetPSOName()).c_str());
			ImGui::Text(("Tag: " + _selectedObj->GetTag()).c_str());
			if (ImGui::Button("Set Parent")) {
				_isParentSelectMode = !_isParentSelectMode;
				_childQueueObj = _isParentSelectMode ? _selectedObj : nullptr;
			}
			ImGui::Separator();

			// Transform
			_selectedObj->GetTransform()->ShowComponentEditorGUI();
		
			// Other Components
			auto& allComponents = _selectedObj->GetAllComponents();
			for (auto& componentVec : allComponents) {
				if (componentVec.size() == 0) continue;

				for (int i = 0; i < componentVec.size(); ++i) {
					ComponentType componentType = componentVec[i]->type;
					if (componentType == ComponentType::Transform) continue;

					if (componentVec[i]->ShowComponentEditorGUI()) {
						_selectedObj->DeleteComponent(componentVec[i]);
						--i;
					}
				}
			}

			ImGui::Separator();

			if (ImGui::Button("Add Component"))
				ImGui::OpenPopup("component_select_popup");

			if (ImGui::BeginPopup("component_select_popup")) {
				auto usableCompCount = magic_enum::enum_count<UsableComponentType>();
				auto compTypeNames = magic_enum::enum_names<UsableComponentType>();

				for (int i = 0; i < usableCompCount; ++i) {
					if (ImGui::Selectable(compTypeNames[i].data())) {
						_selectedObj->AddComponent(ComponentFactory::Create(compTypeNames[i].data()));
					}
				}

				ImGui::EndPopup();
			}
		}
	}
	else if (_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR])
	{
		_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR] = false;
	}
	ImGui::End();
}

void Bulb::EditorGUIManager::ShowResourceDirectory()
{
	ImGuiWindowFlags windowFlags =
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoSavedSettings |
		ImGuiWindowFlags_NoFocusOnAppearing;

	ImGuiViewport* mainViewport = ImGui::GetMainViewport();

	ImVec2 windowPos = ImVec2(0, mainViewport->Size.y);
	ImVec2 windowPivot = ImVec2(0.0f, 1.0f);
	ImVec2 windowSize = ImVec2(mainViewport->Size.x, HEIGHT_GUI_RESOURCEDIR);

	ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always, windowPivot);
	ImGui::SetNextWindowBgAlpha(0.35f);
	ImGui::SetNextWindowSize(windowSize);

	ImGui::SetNextWindowCollapsed(!_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR]);

	if (ImGui::Begin("Resource Directory View", nullptr, windowFlags))
	{
		_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR] = true;

		if (ImGui::Button("Import Asset"))
		{

		}
	}
	else if (_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR])
	{
		_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR] = false;
	}
	ImGui::End();
}

void Bulb::EditorGUIManager::HierarchyObjectRecursion(Transform* transform)
{
	auto* obj = transform->GetGameObject();
	if (obj == nullptr) return;

	ImGuiTreeNodeFlags tree_flags = 
		ImGuiTreeNodeFlags_OpenOnArrow | 
		ImGuiTreeNodeFlags_OpenOnDoubleClick | 
		ImGuiTreeNodeFlags_NavLeftJumpsBackHere;

	if (transform->GetChilds().size() == 0)
		tree_flags |= ImGuiTreeNodeFlags_Leaf;
	if (_selectedObj.get() == obj)
		tree_flags |= ImGuiTreeNodeFlags_Selected;

	bool isActive = obj->IsActive();
	if (!isActive) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.6f, 0.6f, 0.6f, 1.0f));
	bool isNodeOpen = ImGui::TreeNodeEx(obj, tree_flags, "%s", obj->_name.c_str());
	if (!isActive) ImGui::PopStyleColor();

	// left click
	if (ImGui::IsItemClicked(0)) {
		if (_isParentSelectMode && _childQueueObj != nullptr) {
			_childQueueObj->GetTransform()->SetParent(transform);
			_isParentSelectMode = false;
			_childQueueObj = nullptr;
		}
		_selectedObj = obj->shared_from_this();
		if (ImGui::IsMouseDoubleClicked(0)) {
			Bulb::EditorManager::GetEditorCamera()->MoveToTargetObject(_selectedObj->GetTransform());
		}
	}
	// right click
	else if (ImGui::IsItemClicked(1)) {
		_selectedObj = transform->GetGameObject()->shared_from_this();
		ImGui::OpenPopup("ObjectRightClickPopup");
	}
	if (ImGui::BeginPopup("ObjectRightClickPopup")) {
		if (ImGui::Selectable("Delete ##Object")) {
			_selectedObj->Delete();
			_selectedObj = nullptr;
		}
		if (ImGui::Selectable("Duplicate ##Object")) {
			_selectedObj = _selectedObj->Duplicate();
			_selectedObj->SetName(_selectedObj->GetName() + " (copy)");
		}
		if (ImGui::Selectable("Save as Prefab ##Object")) {
			Bulb::ResourceManager::SavePrefabXML(_selectedObj);
		}
		ImGui::EndPopup();
	}

	if (isNodeOpen) {
		auto& childs = transform->GetChilds();
		for (int i = 0; i < childs.size(); ++i) {
			HierarchyObjectRecursion(childs[i].get());
		}
		ImGui::TreePop();
	}
}

void Bulb::EditorGUIManager::ShowMainMenuBar()
{
	if (ImGui::BeginMainMenuBar()) {
		if (ImGui::BeginMenu("File")) {
			ShowMenuFile();
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Edit")) {
			ShowMenuEdit();
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Preferences")) {
			ShowPreferences();
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("View")) {
			ShowView();
			ImGui::EndMenu();
		}

		ImGui::EndMainMenuBar();
	}
}

void Bulb::EditorGUIManager::ShowMenuFile()
{
	if (ImGui::MenuItem("Load Scene", 0, nullptr, !Bulb::EditorManager::IsOnPlay())) {
		Bulb::SceneManager::LoadScene();
	}

	if (ImGui::MenuItem("Save Scene", 0, nullptr, !Bulb::EditorManager::IsOnPlay())) {
		Bulb::SceneManager::SaveScene();
	}

	if (ImGui::MenuItem("Save As..", 0, nullptr, !Bulb::EditorManager::IsOnPlay())) {
		Bulb::SceneManager::SaveScene(true);
	}
}

void Bulb::EditorGUIManager::ShowMenuEdit()
{
	static bool isOnPlay;
	isOnPlay = Bulb::EditorManager::IsOnPlay();
	if (ImGui::MenuItem("Play", 0, nullptr, !isOnPlay)) {
		Bulb::EditorManager::Play();
	}

	if (ImGui::MenuItem("Stop", 0, nullptr, isOnPlay)) {
		Bulb::EditorManager::Stop();
	}
}

void Bulb::EditorGUIManager::ShowPreferences()
{
	if (ImGui::MenuItem("None Mouse Mode", 0, &Bulb::EditorManager::GetInstance()->isNoneMouseMode)) {
		// EditorSetting.ini overwrite
	}
}

void Bulb::EditorGUIManager::ShowView()
{
	if (ImGui::BeginMenu("Debug")) {
		static bool isPysicsDebugRenderEnabled;
		isPysicsDebugRenderEnabled = Bulb::DebugManager::IsPhysicsDebugRenderEnabled();
		if (ImGui::MenuItem("Collider", 0, &isPysicsDebugRenderEnabled)) {
			Bulb::DebugManager::SetPhysicsDebugRenderEnabled(isPysicsDebugRenderEnabled);
		}
		ImGui::EndMenu();
	}
}

void Bulb::EditorGUIManager::DrawGizmo()
{
	if (_selectedObj != nullptr) {
		auto* transform = _selectedObj->GetTransform();
		Bulb::Vector3 pos = transform->GetPosition();
		Bulb::DebugManager::DrawLine(pos, pos + transform->GetRight().Normalize(), { 1.0f, 0.0f, 0.0f, 1.0f });
		Bulb::DebugManager::DrawLine(pos, pos + transform->GetUp().Normalize(), { 0.0f, 1.0f, 0.0f, 1.0f });
		Bulb::DebugManager::DrawLine(pos, pos + transform->GetLook().Normalize(), { 0.0f, 0.0f, 1.0f, 1.0f });
	}
}

void Bulb::EditorGUIManager::ToggleWindows()
{
	if (Bulb::InputManager::IsKeyDown(KeyValue::F1)) {
		_guiToggleValues[TOGGLEVALUE_GUI_CONSOLE] = !_guiToggleValues[TOGGLEVALUE_GUI_CONSOLE];
	}

	// FPS status view
	if (Bulb::InputManager::IsKeyDown(KeyValue::F2)) {
		_guiToggleValues[TOGGLEVALUE_GUI_ENGINESTATUS] = !_guiToggleValues[TOGGLEVALUE_GUI_ENGINESTATUS];
	}

	if (Bulb::InputManager::IsKeyDown(KeyValue::F3)) {
		_guiToggleValues[TOGGLEVALUE_GUI_DEBUGSETTINGS] = !_guiToggleValues[TOGGLEVALUE_GUI_DEBUGSETTINGS];
	}

	if (Bulb::InputManager::IsKeyDown(KeyValue::F4)) {
		_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY] = !_guiToggleValues[TOGGLEVALUE_GUI_HIERARCHY];
	}
	
	if (Bulb::InputManager::IsKeyDown(KeyValue::F5)) {
		_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR] = !_guiToggleValues[TOGGLEVALUE_GUI_INSPECTOR];
	}

	if (Bulb::InputManager::IsKeyDown(KeyValue::F6)) {
		_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR] = !_guiToggleValues[TOGGLEVALUE_GUI_RESOURCEDIR];
	}

	if (Bulb::InputManager::IsKeyDown(KeyValue::F11)) {
		_guiToggleValues[TOGGLEVALUE_GUI_DEMOWINDOW] = !_guiToggleValues[TOGGLEVALUE_GUI_DEMOWINDOW];
	}
}

void Bulb::EditorGUIManager::ShowConsole()
{
	ImGuiWindowFlags windowFlags =
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoSavedSettings;

	ImGuiViewport* mainViewport = ImGui::GetMainViewport();
	ImVec2 windowPos = ImVec2(0, 0);
	ImVec2 windowPivot = ImVec2(0, 0);
	ImVec2 windowSize = ImVec2(480, 300);

	ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always, windowPivot);
	ImGui::SetNextWindowBgAlpha(0.60f);
	ImGui::SetNextWindowSize(windowSize);

	if (ImGui::Begin("Engine Console", &_guiToggleValues[TOGGLEVALUE_GUI_CONSOLE], windowFlags))
	{
		auto& logs = Bulb::DebugManager::GetLogs();
		for (const auto& log : logs)
		{
			ImVec4 textColor;
			switch(log.logLevel)
			{
				case LogLevel::LOG_INFO:
					textColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
					break;
				case LogLevel::LOG_WARN:
					textColor = ImVec4(1.0f, 0.5f, 0.0f, 1.0f);
					break;
				case LogLevel::LOG_ERROR:
					textColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
					break;
			}
			ImGui::TextColored(textColor, "%.2f: [%s] %s", log.time, log.className.c_str(), log.message.c_str());
		}
	}
	ImGui::End();
}

