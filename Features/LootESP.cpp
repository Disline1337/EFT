#include "Features.hpp"
#include "Core/Core.hpp"
#include "Render/Render.hpp"

uintptr_t GetLootObject(uintptr_t m_LootArray, uint32_t index)
{
	return Memory::Read<uintptr_t>(m_LootArray + (index * 0x8) + 0x20);
}

Vector3 GetObjectLocation(uint64_t interactive)
{
	if (!Memory::IsAddressValid(interactive))
		return Vector3();

	const auto base_object = Memory::Read<uint64_t>(interactive + 0x10);

	if (!Memory::IsAddressValid(base_object))
		return Vector3();

	const auto game_object = Memory::Read<uint64_t>(base_object + 0x30);

	if (!Memory::IsAddressValid(game_object))
		return Vector3();

	const auto object_class = Memory::Read<uint64_t>(game_object + 0x30);

	if (!Memory::IsAddressValid(object_class))
		return Vector3();

	auto transform = Memory::Read<uint64_t>(object_class + 0x8);

	if (!Memory::IsAddressValid(transform))
		return Vector3();

	Transform* containerTransform = *reinterpret_cast<Transform**>(uintptr_t(transform) + 0x28);

	if (!Memory::IsAddressValid(containerTransform))
		return Vector3();

	Vector3 containerLocation = Vector3();
	containerTransform->Position(&containerLocation);

	return containerLocation;
}

void CFeatures::LootESP(uint64_t m_GameWorld)
{
	const auto unity_list = Memory::Read<uintptr_t>(m_GameWorld + 0xC8);

	const auto LootArray = Memory::Read<uintptr_t>(unity_list + 0x10);

	const auto LootCount = Memory::Read<uint32_t>(unity_list + 0x18);

	//const auto loot_list = Memory::Read<uintptr_t>(unity_list + 0x10);
	//if (!loot_list)
	//	return;

	//const auto loot_count = Memory::Read<uint32_t>(unity_list + 0x18);
	//if (!loot_count)
	//	return;

	for (unsigned int i = 0; i < LootCount; i++)
	{
		auto lootObject = Memory::Read<uintptr_t>(LootArray + (i * 0x8) + 0x20);

		if (!Memory::IsAddressValid(lootObject) || !lootObject)
			continue;

		uintptr_t lootProfile = Memory::Read<uintptr_t>(lootObject + 0x10);

		if (!Memory::IsAddressValid(lootProfile) || !lootProfile)
			continue;

		uintptr_t lootInteractive = Memory::Read<uintptr_t>(lootProfile + 0x28);

		if (!Memory::IsAddressValid(lootInteractive) || !lootInteractive)
			continue;

		uintptr_t lootInteractItem = Memory::Read<uintptr_t>(lootInteractive + 0xB0);

		if (lootInteractItem != 0)
			continue;

		uintptr_t lootItemOwner = Memory::Read<uintptr_t>(lootInteractive + 0x120);//EFT.Interactive.LootableContainer->ItemOwner 0x108

		if (!Memory::IsAddressValid(lootItemOwner) || !lootItemOwner)
			continue;

		uintptr_t lootContainer = Memory::Read<uintptr_t>(lootItemOwner + 0xC0);

		if (!Memory::IsAddressValid(lootContainer) || !lootContainer)
			continue;

		uintptr_t lootGrids = Memory::Read<uintptr_t>(lootContainer + 0x70);

		if (!Memory::IsAddressValid(lootGrids) || !lootGrids)
			continue;

		auto containerPosition = GetObjectLocation(lootObject);

		if (containerPosition.Zero())
			continue;

		auto containterDistance = local_player->GetCameraPosition().Distance(containerPosition);

		//if (containterDistance > ContainerDistance)
		//	continue;

		uintptr_t lootGrid = Memory::Read<uintptr_t>(lootGrids + 0x20);

		if (!Memory::IsAddressValid(lootGrid) || !lootGrid)
			continue;

		uintptr_t lootDict = Memory::Read<uintptr_t>(lootGrid + 0x40);

		if (!Memory::IsAddressValid(lootDict) || !lootDict)
			continue;

		uintptr_t lootDictionary = Memory::Read<uintptr_t>(lootDict + 0x10);

		if (!Memory::IsAddressValid(lootDictionary) || !lootDictionary)
			continue;

		uintptr_t lootEntries = Memory::Read<uintptr_t>(lootDictionary + 0x18);

		if (!Memory::IsAddressValid(lootEntries) || !lootEntries)
			continue;

		int lootEntryCount = Memory::Read<int32_t>(lootDictionary + 0x40);

		if (lootEntryCount < 1)
			continue;

		Vector3 containerPosition2D = Core::m_Camera->WorldToScreen(containerPosition);

		if (containerPosition2D.Zero())
			continue;

		int add_y = 0;

		for (int j = 0; j < lootEntryCount; j++)
		{
			uintptr_t lootItem = Memory::Read<uintptr_t>(lootEntries + (0x28 + (j * 0x18)));

			uintptr_t lootItemTemplate = Memory::Read<uintptr_t>(lootItem + 0x40);

			if (!Memory::IsAddressValid(lootItemTemplate) || !lootItemTemplate)
				continue;

			uintptr_t templateName = Memory::Read<uintptr_t>(lootItemTemplate + 0x58);//0xB0
			std::wstring name = reinterpret_cast<wchar_t*>(templateName + 0x14);

			if (name.empty())
				continue;

			CRender::text({ containerPosition2D.x, containerPosition2D.y + add_y }, { 255,255,255 }, 12.f, true, true, name);
			add_y += 13;
		}
	}
}