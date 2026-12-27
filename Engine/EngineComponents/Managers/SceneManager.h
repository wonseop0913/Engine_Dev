#pragma once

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

	static void LoadScene();
	static void LoadScene(string sceneName, bool isFullPath = false);
	static void LoadSceneOnRender(string scenePath);

	static void SaveScene(bool saveAs = false);
	static void SaveScene(string scenePath, bool isFullPath = false);

private:
	static SceneManager* s_instance;

	bool _isInitialized = false;

	string _currentSceneName = "";

	string _currentScenePath = "";
	string _queuedScenePath = "";
};


}
