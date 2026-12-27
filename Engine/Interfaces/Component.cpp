#include "pch.h"
#include "Component.h"

UINT Component::_idCount = 0;

Component::Component(ComponentType type) : type(type)
{
	_id = _idCount++;
}

Component::~Component()
{

}

GameObject* Component::GetGameObject()
{
	return _gameObject.lock().get();
}

Transform* Component::GetTransform()
{
	auto owner = _gameObject.lock();
	return owner ? owner->GetTransform() : nullptr;
}
