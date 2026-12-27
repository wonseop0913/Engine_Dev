#include "pch.h"
#include "BulbApplication.h"

BulbApplication* BulbApplication::s_instance = nullptr;

BulbApplication::~BulbApplication()
{
#ifdef PRINT_DEBUG_CONSOLE_LOG
	cout << "Released - ResourceManager\n";
#endif
}

BulbApplication* BulbApplication::GetInstance()
{
	if (s_instance == nullptr)
		s_instance = new BulbApplication();
	return s_instance;
}

Bulb::ProcessResult BulbApplication::Delete()
{
	if (s_instance != nullptr) {
		delete s_instance;
		s_instance = nullptr;
		return Bulb::ProcessResult::SUCCESS;
	}
	return Bulb::ProcessResult::FAILED_INSTANCE_NOT_FOUND;
}

HINSTANCE BulbApplication::GetAppInst() const
{
	return _hAppInst;
}

void BulbApplication::SetAppInst(HINSTANCE hInstance, AppDesc appDesc)
{
	_hAppInst = hInstance;
	GRAPHIC->SetAppDesc(appDesc);
}

AppStatus BulbApplication::GetAppStatus() const
{
	return _appStatus;
}

void BulbApplication::SetAppStatus(AppStatus appStatus)
{
	_appStatus = appStatus;
}

int BulbApplication::Run()
{
	if (!Init())
		return 0;

	Bulb::DebugManager::Log("Application Initialized");

	MSG msg = { 0 };

	TIME->Reset();

	Bulb::DebugManager::Log("Timer Reset");

	while (msg.message != WM_QUIT)
	{
		// If there are Window messages then process them.
		if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		// Otherwise, do animation/game stuff.
		else
		{
			if (_isExitReserved) {
				SendMessage(GRAPHIC->GetMainWnd(), WM_CLOSE, 0, 0);
				continue;
			}

			TIME->Tick();

			PreUpdate();
			Update();
		}
	}

	ExitApplication();

	return (int)msg.wParam;
}

void BulbApplication::QuitApplication()
{
	_isExitReserved = true;
}

// 각 코어시스템별 초기화 진행
bool BulbApplication::Init()
{
	if (!TIME->Init())
		return false;
	if (!GRAPHIC->Init())
		return false;

	ComponentFactory::Init();
	Bulb::ThreadManager::GetInstance()->Init();
	Bulb::RenderManager::GetInstance()->Init();
	FILEIO->Init();
	Bulb::SoundManager::GetInstance()->Init();
	Bulb::UIManager::GetInstance()->Init();
	Bulb::PhysicsManager::GetInstance()->Init();
	Bulb::SceneManager::GetInstance()->Init();
	Bulb::InputManager::GetInstance()->Init();
	Utils::Init();

	Bulb::DebugManager::GetInstance()->Init();
#ifdef BULB_EDITOR
	Bulb::EditorManager::GetInstance()->Init();
#endif

	return true;
}

void BulbApplication::PreUpdate()
{
	if (!_appStatus.appPaused) {
		Bulb::SceneManager::GetInstance()->PreUpdate();
		Bulb::DebugManager::GetInstance()->PreUpdate();
		Bulb::PhysicsManager::GetInstance()->PreUpdate();
		Bulb::RenderManager::GetInstance()->PreUpdate();
	}
}

void BulbApplication::Update()
{
	if (!_appStatus.appPaused) {
		Bulb::InputManager::GetInstance()->Update();
		GRAPHIC->Update();
		Bulb::PhysicsManager::GetInstance()->Update();
		Bulb::RenderManager::GetInstance()->Update();
		Bulb::AnimationManager::GetInstance()->Update();
		Bulb::EngineStatusManager::GetInstance()->Update();
		Bulb::SoundManager::GetInstance()->Update();
		Bulb::UIManager::GetInstance()->Update();
#ifdef BULB_EDITOR
		Bulb::EditorGUIManager::GetInstance()->Update();
		//EDITORGUI->Update();
#endif
		Bulb::DebugManager::GetInstance()->Update();

		GRAPHIC->LateUpdate();
		Bulb::PhysicsManager::GetInstance()->LateUpdate();

		Bulb::RenderManager::GetInstance()->Render();
	}
	else
	{
		Sleep(100);
	}
}

void BulbApplication::ExitApplication()
{
	Bulb::InputManager::Delete();
#ifdef BULB_EDITOR
	Bulb::EditorManager::Delete();
#endif
	Bulb::DebugManager::Delete();
	Bulb::SceneManager::Delete();
	FILEIO->Delete();
	Bulb::ResourceManager::Delete();
#ifdef BULB_EDITOR
	Bulb::EditorGUIManager::Delete();
#endif
	Bulb::RenderManager::Delete();
	Bulb::UIManager::Delete();
	Bulb::PhysicsManager::Delete();
	Bulb::ParticleManager::Delete();
	Bulb::SkeletonManager::Delete();
	Bulb::AnimationManager::Delete();
	Bulb::EngineStatusManager::Delete();
	Bulb::SoundManager::Delete();
	Bulb::ThreadManager::Delete();

	GRAPHIC->Delete();
	TIME->Delete();

	PostQuitMessage(0);
}
