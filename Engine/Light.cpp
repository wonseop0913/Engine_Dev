#include "pch.h"
#include "Light.h"

Light::Light() : Component(ComponentType::Light)
{
	_numFramesDirty = Bulb::RenderManager::GetNumFrameResources();
}

Light::Light(XMFLOAT4 diffuse) : Component(ComponentType::Light), diffuse(diffuse)
{
	_numFramesDirty = Bulb::RenderManager::GetNumFrameResources();
}

Light::~Light()
{
	cout << "Released - Light:" << _id << "\n";
}

void Light::SetFramesDirty()
{
	_numFramesDirty = Bulb::RenderManager::GetNumFrameResources();
}

