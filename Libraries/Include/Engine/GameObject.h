#pragma once
#include "ObjectHandle.h"

#pragma region 전방선언
class Geometry;
class Material;
class Component;
class MeshRenderer;
class SkinnedMeshRenderer;
class Transform;
class Camera;
class Rigidbody;
class Animator;
class ParticleEmitter;
class CharacterController;
class DirectionalLight;
class AudioSource;

namespace Bulb {
	class EditorGUIManager;
	class SceneManager;
}
#pragma endregion

class GameObject;
using GameObjectHandle = Bulb::ObjectHandle<GameObject>;

class BULB_API GameObject : public enable_shared_from_this<GameObject>
{
	friend class GameObject;
	friend class Bulb::SceneManager;
#ifdef BULB_EDITOR
	friend class Bulb::EditorGUIManager;
#endif

public:
	GameObject();
	~GameObject();

	GameObjectHandle GetHandle() const { return _handle; }
	// Resolves a scene handle without retaining the object.
	static GameObject* Resolve(GameObjectHandle handle);

	void Init();
	void PreUpdate();
	void Update();
	void Render(ID3D12GraphicsCommandList* cmdList, UINT renderState = 0);

	void OnCollisionEnter(shared_ptr<GameObject> other);
	void OnCollision(shared_ptr<GameObject> other);
	void OnCollisionExit(shared_ptr<GameObject> other);

	void OnDestroy();

public:
	static shared_ptr<GameObject> Instantiate();

	static shared_ptr<GameObject> LoadPrefab(string filePath);

	// Returns added component. Returns a component that already exists if duplicate additions are not possible, such as Transform.
	shared_ptr<Component> AddComponent(shared_ptr<Component> component);
	// Non-owning pointers. Invalid after the component or object is destroyed.
	template<typename T>
	T* GetComponent();
	Transform* GetTransform();

	template<typename T>
	const vector<shared_ptr<T>>& GetAllComponents();

	void DeleteComponent(shared_ptr<Component> component);

	int GetComponentCount() { return _componentCount; }

	array<vector<shared_ptr<Component>>, COUNT_COMPONENTTYPE> GetAllComponents() { return _components; }

	template<typename T>
	ComponentType GetComponentType();

	int GetComponentTypeIndex(ComponentType type);

	// 인스턴스 ID는 프리팹에 저장하지 않는 정보
	// CB 인덱스와 다르게 숫자 밀려도 상관없음. 그냥 식별할 수 있기만 하면 됨.
	// 그래서 Setter 구현해두지 않음.
	int GetId() { return _id; }

	string GetName() { return _name; };
	void SetName(const string& name) { _name = name; }

	string GetPSOName() { return _psoName; }
	void SetPSOName(const string& name);

	string GetTag() { return _tag; }
	void SetTag(const string& tag) { _tag = tag; }

	void SetFramesDirty();
	int GetFramesDirty() { return _numFramesDirty; }
	void ReleaseFramesDirty() { _numFramesDirty -= 1; }

	bool IsActive() { 
		return _isActive && _parentInactiveStack == 0;
	}
	void SetActive(bool flag);

	bool IsPrefab() { return _isPrefab; }
	string GetPrefabPath() { return _prefabPath; }
	void SetPrefabPath(string path);

	shared_ptr<GameObject> Duplicate();

	void Delete(float time = 0);

	GameObjectSnapshot CaptureSnapshot();
	void RestoreSnapshot(GameObjectSnapshot snapshot);
	bool IsSnapshotCaptured() { return _isSnapshotCaptured; }

private:
	void SetChildInactiveStack(bool flag);

public:
	D3D12_PRIMITIVE_TOPOLOGY primitiveType;

	UINT objectID;

private:
	GameObjectHandle _handle;

	static UINT32 _preUpdateBypassFlag;
	static UINT32 _updateBypassFlag;
	static UINT32 _renderBypassFlag;

	static int _idCount;
	int _id;
	string _name;
	string _psoName;
	string _tag;

	// isActive -> 해당 오브젝트 자체의 활성화 여부
	// parentInactiveStack -> 부모 오브젝트들의 비활성화 여부, 1 이상이면 isActive = false인 경우라도 비활성화
	bool _isActive = true;
	int _parentInactiveStack = 0;
	bool _isInitialized;
	int _numFramesDirty;

	float _deleteTime = 0.0f;
	bool _isDeleteReserved = false;
	bool _isDestroyed = false;

	int _componentCount = 0;
	array<vector<shared_ptr<Component>>, COUNT_COMPONENTTYPE> _components;

	bool _isPrefab = false;
	string _prefabPath;

	bool _isSnapshotCaptured = false;
};

template<typename T>
T* GameObject::GetComponent()
{
    int index = GetComponentTypeIndex(GetComponentType<T>());
    if (index < 0) return nullptr;
    for (const auto& component : _components[index]) {
        if (auto* result = dynamic_cast<T*>(component.get()))
            return result;
    }
    return nullptr;
}

template<typename T>
ComponentType GameObject::GetComponentType()
{
	if (is_same_v<MeshRenderer, T>)
		return ComponentType::MeshRenderer;
	if (is_same_v<SkinnedMeshRenderer, T>)
		return ComponentType::SkinnedMeshRenderer;
	if (is_same_v<Transform, T>)
		return ComponentType::Transform;
	if (is_same_v<Camera, T>)
		return ComponentType::Camera;
	if (is_same_v<Rigidbody, T>)
		return ComponentType::Rigidbody;
	if (is_same_v<Animator, T>)
		return ComponentType::Animator;
	if (is_base_of_v<Script, T>)
		return ComponentType::Script;
	if (is_same_v<ParticleEmitter, T>)
		return ComponentType::ParticleEmitter;
	if (is_same_v<CharacterController, T>)
		return ComponentType::CharacterController;
	if (is_same_v<AudioSource, T>)
		return ComponentType::AudioSource;

	return ComponentType::Undefined;
}
