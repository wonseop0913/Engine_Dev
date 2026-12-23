#pragma once
#include "Resource.h"
#include "AudioClip.h"

#define DEFAULT_MESH_SKYBOX				L"Mesh_SkyboxSphere"
#define DEFAULT_MESH_BOX				L"Mesh_BasicBox"
#define DEFAULT_MESH_SPHERE				L"Mesh_BasicSphere"
#define DEFAULT_MESH_QUAD				L"Mesh_BasicQuad"
#define DEFAULT_MESH_QUAD_TWOSIDED		L"Mesh_BasicQuadTwoSided"

#define SHADER_VERTEX_DEFAULT			L"defaultVS"
#define SHADER_VERTEX_SKINNED			L"skinnedVS"
#define SHADER_VERTEX_SKYBOX			L"skyboxVS"
#define SHADER_VERTEX_SHADOW			L"shadowVS"
#define SHADER_VERTEX_SKINNEDSHADOW		L"skinnedShadowVS"
#define SHADER_VERTEX_DEBUG				L"debugVS"
#define SHADER_VERTEX_PARTICLE			L"particleVS"
#define SHADER_VERTEX_TERRAIN			L"terrainVS"
#define SHADER_VERTEX_TERRAINSHADOW		L"terrainShadowVS"
#define SHADER_VERTEX_UI				L"uiVS"
#define SHADER_VERTEX_POSTPROCESSING	L"postprocessingVS"

#define SHADER_PIXEL_DEFAULT			L"defaultPS"
#define SHADER_PIXEL_SKYBOX				L"skyboxPS"
#define SHADER_PIXEL_SHADOW				L"shadowPS"
#define SHADER_PIXEL_DEBUG				L"debugPS"
#define SHADER_PIXEL_PARTICLE			L"particlePS"
#define SHADER_PIXEL_TERRAIN			L"terrainPS"
#define SHADER_PIXEL_UI					L"uiPS"
#define SHADER_PIXEL_POSTPROCESSING		L"postprocessingPS"

#define SHADER_COMPUTE_PARTICLE			L"particleCS"

#define SHADER_GEOMETRY_PARTICLE		L"particleGS"

class Mesh;

namespace Bulb {
class BULB_API ResourceManager
{
	friend class ::BulbApplication;
	friend class Bulb::RenderManager;

private:
	static Bulb::ProcessResult Delete();
	ResourceManager() = default;
	~ResourceManager();

	void Init();

public:
	ResourceManager(const ResourceManager& rhs) = delete;
	ResourceManager& operator=(const ResourceManager& rhs) = delete;

	static ResourceManager* GetInstance();

	template<typename T>
	static bool Add(const wstring& key, shared_ptr<T> resource);

	template<typename T>
	static shared_ptr<T> Get(const wstring& key);

	template<typename T>
	static const map<wstring, shared_ptr<Resource>> GetByType();

	template<typename T>
	static ResourceType GetResourceType();

	static bool CheckResourceExists(const string& filePath);

	static void SaveMesh(shared_ptr<Mesh> mesh, const string& filePath = "");
	static void SaveAnimation(shared_ptr<Animation> animation, const string& filePath = "");
	static void SaveBone(map<string, BoneData> bones, const string& boneName, const string& filePath = "");
	static void SavePrefab(shared_ptr<GameObject> prefabObject, const string& filePath = "");

	// Use On Devlope Process
	static void SavePrefabXML(shared_ptr<GameObject> prefabObject, const string& filePath = RESOURCE_PATH_PREFAB);

	static shared_ptr<Mesh> LoadMesh(const string& filePath);
	static shared_ptr<Animation> LoadAnimation(const string& filePath);
	static map<string, BoneData> LoadBone(const string& filePath);

	// Use isLegacyComponent parameter when only ComponentType enum data changed!!
	static vector<shared_ptr<GameObject>> LoadPrefab(const string& filePath, bool isLegacyComponent = false);

	static shared_ptr<GameObject> LoadPrefabXML(const string& filePath);

	static ComponentType MapLegacyComponentType(UINT32 legacyType);

	/* FOR EDITOR ONLY */
	static void LoadEntireResources();
	static void LoadMeshes();

private:
	static ResourceManager* s_instance;

	using KeyObjMap = map<wstring, shared_ptr<Resource>>;
	array<KeyObjMap, RESOURCE_TYPE_COUNT> _resources;
	set<string> _resourcePaths;

	void SavePrefabRecursive(HANDLE fileHandle, shared_ptr<GameObject> object, int parentIdx, const string& prefabName);

	void SavePrefabXMLRecursive(tinyxml2::XMLElement* objsElem, shared_ptr<GameObject> object);
	void LoadPrefabXMLRecursive(tinyxml2::XMLElement* objsElem, shared_ptr<GameObject> parent);
};

template<typename T>
bool ResourceManager::Add(const wstring& key, shared_ptr<T> resource)
{
	ResourceType type = GetResourceType<T>();
	KeyObjMap& keyObjMap = GetInstance()->_resources[static_cast<UINT8>(type)];

	// 중복 추가 방지
	auto found = keyObjMap.find(key);
	if (found != keyObjMap.end())
		return false;

	GetInstance()->_resourcePaths.insert(static_pointer_cast<Resource>(resource)->GetPath());
	keyObjMap[key] = resource;
	return true;
}

template<typename T>
shared_ptr<T>
ResourceManager::Get(const wstring& key)
{
	ResourceType type = GetResourceType<T>();
	KeyObjMap& keyObjMap = GetInstance()->_resources[static_cast<UINT8>(type)];

	auto found = keyObjMap.find(key);
	if (found != keyObjMap.end())
		return static_pointer_cast<T>(keyObjMap[key]);

	return nullptr;
}

template<typename T>
const map<wstring, shared_ptr<Resource>>
ResourceManager::GetByType()
{
	ResourceType type = GetResourceType<T>();
	return GetInstance()->_resources[static_cast<UINT8>(type)];
	/*
	if (type != ResourceType::Undefined)
		return GetInstance()->_resources[static_cast<UINT8>(type)];

	return nullptr;
	*/
}

template<typename T>
ResourceType ResourceManager::GetResourceType()
{
	if (is_same_v<T, Mesh>)
		return ResourceType::Mesh;
	if (is_same_v<T, Texture>)
		return ResourceType::Texture;
	if (is_same_v<T, Material>)
		return ResourceType::Material;
	if (is_same_v<T, Shader>)
		return ResourceType::Shader;
	if (is_same_v<T, AudioClip>)
		return ResourceType::AudioClip;

	return ResourceType::Undefined;
}

}
