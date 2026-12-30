#pragma once
#include "ObjectHandle.h"

namespace Bulb {
class BULB_API SceneManager
{
	friend class ::BulbApplication;

private:
	static Bulb::ProcessResult Delete();
	SceneManager() = default;
	~SceneManager();

	void Init();
	void PreUpdate();

	void InitializeScene();

	void ReadGameObjectData(tinyxml2::XMLElement* objsElem, shared_ptr<GameObject> parent);
	void WriteGameObjectData(tinyxml2::XMLElement* objsElem, shared_ptr<GameObject> go);

public:
	SceneManager(const SceneManager& rhs) = delete;
	SceneManager& operator=(const SceneManager& rhs) = delete;

	static SceneManager* GetInstance();

	static shared_ptr<GameObject> AddGameObject(shared_ptr<GameObject> obj);
	static void DeleteGameObject(shared_ptr<GameObject> obj);
	static const vector<shared_ptr<GameObject>>& GetObjects() { return GetInstance()->_objects; }
	static shared_ptr<GameObject> GetObject(string objName);
	static shared_ptr<GameObject> GetObjectWithTag(string tag);
	// Returns nullptr when the handle is unset or the object has left the scene.
	static GameObject* Resolve(GameObjectHandle handle);

	static void LoadScene();
	static void LoadScene(string sceneName, bool isFullPath = false);
	static void LoadSceneOnRender(string scenePath);

	static void SaveScene(bool saveAs = false);
	static void SaveScene(string scenePath, bool isFullPath = false);

private:
	static SceneManager* s_instance;

	vector<shared_ptr<GameObject>> _objects;
	ObjectHandleRegistry<GameObject> _objectHandles;

	bool _isInitialized = false;

	string _currentSceneName = "";

	string _currentScenePath = "";
	string _queuedScenePath = "";
};


}
