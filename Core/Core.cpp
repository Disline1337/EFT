#include "Core.hpp"

#include "Offsets/Offsets.h"

GameObjectManager* Core::m_GOM = nullptr;
Camera* Core::m_Camera = nullptr;
uintptr_t Core::m_FPSCamera = 0;

Camera* Core::GetMainCamera()
{
	//48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? E8 ? ? ? ? 48 8B 58 || FindMainCamera
	static const auto procedure = reinterpret_cast<Camera * (__fastcall*)()>(Unity::UnityPlayer + Offsets::Camera::get_main);

	return procedure();
}

HWND Core::GetGameHWND()
{
	return *reinterpret_cast<HWND*>(Unity::UnityGameWindow);
}

GameObjectManager* Core::GetObjectManager()
{
	return *reinterpret_cast<GameObjectManager**>(Unity::UnityGameObjectManager);
}