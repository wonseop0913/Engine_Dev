#include "pch.h"
#include "EntityBase.h"

REGISTER_COMPONENT(EntityBase)

GameObject* EntityBase::GetTargetObject() const
{
	return GameObject::Resolve(targetObj);
}

Transform* EntityBase::GetTargetTransform() const
{
	auto* target = GetTargetObject();
	auto* entity = target ? target->GetComponent<EntityBase>() : nullptr;
	return entity ? entity->GetCenterTransform() : nullptr;
}
