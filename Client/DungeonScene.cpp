#include "pch.h"
#include "DungeonScene.h"
#include "PlayerScript.h"
#include "EnemyScript.h"
#include "TPVCamera.h"

DungeonScene::~DungeonScene()
{
	camera.reset();
	tpvCamera.reset();
	tpvCameraArm.reset();
	player.reset();
	
	for (shared_ptr<GameObject> go : gameObjects)
		go.reset();
}

void DungeonScene::Init()
{
	{
		auto skybox = make_shared<GameObject>();
		skybox->SetName("skybox");
		skybox->AddComponent(make_shared<MeshRenderer>());
		skybox->GetComponent<MeshRenderer>()->SetMesh(Bulb::ResourceManager::Get<Mesh>(L"Mesh_SkyboxSphere"));
		skybox->GetComponent<MeshRenderer>()->SetMaterial(Bulb::ResourceManager::Get<Material>(L"Mat_DefaultSkybox"));
		skybox->SetPSOName(PSO_SKYBOX);
		gameObjects.push_back(skybox);
		Bulb::RenderManager::SetSkyboxTexture(Bulb::ResourceManager::Get<Texture>(L"Tex_DefaultSkybox"));
	}

	{
		camera = make_shared<GameObject>();
		camera->SetName("camera");
		camera->AddComponent(make_shared<Camera>());
		gameObjects.push_back(camera);
	}

	{
		auto globalLight = make_shared<GameObject>();
		globalLight->SetName("GlobalLight");
		XMFLOAT4 ambient = { 1.0f, 1.0f, 1.0f, 1.0f };
		XMFLOAT4 diffuse = { 1.0f, 1.0f, 1.0f, 1.0f };
		XMFLOAT4 specular = { 1.0f, 1.0f, 1.0f, 1.0f };
		globalLight->AddComponent(make_shared<DirectionalLight>(ambient, diffuse, specular));
		globalLight->GetTransform()->LookAt(Vector3(1.0f, -2.0f, 1.0f));
		gameObjects.push_back(globalLight);
	}

	{
		auto loadedObjects = Bulb::ResourceManager::LoadPrefab("Paladin WProp J Nordstrom");
		player = loadedObjects[0];
		player->GetComponent<Animator>()->SetBone("Paladin WProp J Nordstrom");
		gameObjects.insert(gameObjects.end(), loadedObjects.begin(), loadedObjects.end());
		player->AddComponent(ComponentFactory::Create("PlayerScript"));
		player->GetTransform()->SetPosition(Vector3(0.0f, 0.0f, 3.0f));
	}

	{
		auto brute = Bulb::ResourceManager::LoadPrefab("Brute");
		brute[0]->GetComponent<Animator>()->SetBone("Brute");
		shared_ptr<EnemyScript> enemyScript = static_pointer_cast<EnemyScript>(ComponentFactory::Create("EnemyScript"));
		enemyScript->target = player;
		brute[0]->AddComponent(enemyScript);
		gameObjects.insert(gameObjects.end(), brute.begin(), brute.end());
	}

	{
		tpvCamera = make_shared<GameObject>();
		tpvCamera->SetName("TPVCamera");
		tpvCameraArm = make_shared<GameObject>();
		tpvCameraArm->SetName("CameraArm");
		tpvCameraArm->GetTransform()->SetParent(tpvCamera->GetTransform());

		auto tpvCameraScript = static_pointer_cast<TPVCamera>(ComponentFactory::Create("TPVCamera"));
		tpvCameraScript->armTransform = tpvCameraArm->GetTransform();
		tpvCameraScript->cameraTransform = camera->GetTransform();
		tpvCameraScript->onwerTransform = player->GetTransform();
		tpvCameraScript->offset = Vector3(0.0f, 1.5f, 0.0f);

		static_pointer_cast<PlayerScript>(player->GetComponent<Script>())->tpvCameraScript = tpvCameraScript;

		tpvCamera->AddComponent(tpvCameraScript);
		gameObjects.push_back(tpvCamera);
	}

	{
		Bulb::ResourceManager::LoadMesh("Dungeon assets\\Tiles4x4");
		for (int z = -2; z <= 2; z++) {
			for (int x = -2; x <= 2; x++) {
				auto floorTile = make_shared<GameObject>();
				floorTile->SetName("FloorTiles");
				floorTile->AddComponent(make_shared<MeshRenderer>());
				floorTile->GetComponent<MeshRenderer>()->SetMesh(Bulb::ResourceManager::Get<Mesh>(L"Tiles4x4"));
				floorTile->GetComponent<MeshRenderer>()->SetMaterial(Bulb::ResourceManager::Get<Material>(L"Stone wall"));
				floorTile->AddComponent(make_shared<Rigidbody>());
				floorTile->GetComponent<Rigidbody>()->SetStatic(true);
				floorTile->GetComponent<Rigidbody>()->SetGravity(false);
				floorTile->GetTransform()->SetPosition({ 4.0f * x, 0, 4.0f * z });
				floorTile->GetTransform()->SetRotation({ -90, 0, 0 });

				gameObjects.push_back(floorTile);
			}
		}
	}

	while (gameObjects.size() > 0)
	{
		Bulb::RenderManager::AddGameObject(gameObjects[0]);
		for (auto& t : gameObjects[0]->GetTransform()->GetChilds())
		{
			gameObjects.push_back(t->GetGameObject());
		}
		gameObjects.erase(gameObjects.begin());
	}

	camera.reset();
	tpvCamera.reset();
	tpvCameraArm.reset();
	player.reset();
	gameObjects.clear();


	Bulb::InputManager::SetMouseCenterFixMode(!Bulb::InputManager::IsMouseCenterFixed());
	ShowCursor(Bulb::InputManager::IsMouseCenterFixed() ? FALSE : TRUE);
}

void DungeonScene::Update()
{
	if (Bulb::InputManager::IsKeyDown(V)) {
		shared_ptr<GameObject> go = make_shared<GameObject>();
		shared_ptr<MeshRenderer> mr = make_shared<MeshRenderer>();
		go->AddComponent(mr);
		mr->SetMesh(Bulb::ResourceManager::Get<Mesh>(DEFAULT_MESH_SPHERE));
		mr->SetMaterial(Bulb::ResourceManager::Get<Material>(L"Mat_Default"));
		go->GetTransform()->SetPosition({ 0.0f, 0.0f, 5.0f });
		Bulb::RenderManager::AddGameObject(go);
	}
}
