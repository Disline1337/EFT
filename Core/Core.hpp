#pragma once
#include "Memory/Memory.hpp"
#include "SDK/Unity.hpp"

struct Camera;

class Core
{
public:
	static GameObjectManager* m_GOM;
	static Camera* m_Camera;
	static uintptr_t m_FPSCamera;

	static Camera* GetMainCamera();
	static HWND GetGameHWND();
	static GameObjectManager* GetObjectManager();

	static uint64_t GetGameObject(uint64_t component)
	{
		if (!component)
			return 0;

		const auto baseObject = Memory::Read<uint64_t>(component + 0x10);

		if (!baseObject)
			return 0;

		const auto gameObject = Memory::Read<uint64_t>(baseObject + 0x30);

		if (!gameObject)
			return 0;

		return gameObject;
	}

	static uint64_t GetComponentFromObject(uint64_t objectPtr, const char* componentName)
	{
		if (!objectPtr)
			return 0;

		uint64_t components = Memory::Read<uint64_t>(objectPtr + 0x30);

		if (!components)
			return 0;

		for (int i = 0x8; i < 0x300; i += 0x10)
		{
			uint64_t component = Memory::Read<uint64_t>(Memory::Read<uint64_t>(components + i) + 0x28);

			if (!component)
				continue;

			uintptr_t componentClass = Memory::Read<uintptr_t>(component + 0x0);

			if (componentClass)
			{
				componentClass = Memory::Read<uintptr_t>(componentClass + 0x0);

				if (componentClass)
				{
					componentClass = Memory::Read<uintptr_t>(componentClass + 0x0);

					if (componentClass)
						componentClass = Memory::Read<uintptr_t>(componentClass + 0x48);
				}
			}

			char objectName[256] = { };
			Memory::copy(componentClass, &objectName, sizeof(objectName));

			if (strlen(objectName) != 0 && strcmp(objectName, componentName) == 0)
				return component;
		}

		return 0;
	}

	static uint64_t GetObjectFromList(uint64_t listPtr, uint64_t lastObjectPtr, const char* objectName)
	{
		char name[256];
		uint64_t className;

		BaseObject activeObject = Memory::ReadCopy<BaseObject>(listPtr);
		BaseObject lastObject = Memory::ReadCopy<BaseObject>(lastObjectPtr);

		if (activeObject.object != 0x0)
		{
			while (activeObject.object != 0 && activeObject.object != lastObject.object)
			{
				className = Memory::ReadCopy<uint64_t>(activeObject.object + 0x60);
				Memory::copy(className + 0x0, &name, sizeof(name));

				if (strcmp(name, objectName) == 0)
					return activeObject.object;

				activeObject = Memory::ReadCopy<BaseObject>(activeObject.nextObjectLink);
			}
		}

		if (lastObject.object != 0x0)
		{
			className = Memory::ReadCopy<uint64_t>(lastObject.object + 0x60);
			Memory::copy(className + 0x0, &name, 256);

			if (strcmp(name, objectName) == 0)
				return lastObject.object;
		}

		return uint64_t();
	}
};
