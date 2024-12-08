#include "Features.hpp"
#include "Core/Core.hpp"
#include "Menu/ui.hpp"
#include "Render/Render.hpp"

Vector3 GetObjectLocation(uint64_t interactive)
{
	if (!Memory::IsAddressValid(interactive))
		return {};

	const auto base_object = Memory::Read<uint64_t>(interactive + 0x10);

	if (!Memory::IsAddressValid(base_object))
		return {};

	const auto game_object = Memory::Read<uint64_t>(base_object + 0x30);

	if (!Memory::IsAddressValid(game_object))
		return {};

	const auto object_class = Memory::Read<uint64_t>(game_object + 0x30);

	if (!Memory::IsAddressValid(object_class))
		return {};

	auto transform = Memory::Read<uint64_t>(object_class + 0x8);

	if (!Memory::IsAddressValid(transform))
		return {};

	Transform* containerTransform = *reinterpret_cast<Transform**>(uintptr_t(transform) + 0x28);

	if (!Memory::IsAddressValid(containerTransform))
		return {};

	Vector3 containerLocation = Vector3();
	containerTransform->Position(&containerLocation);

	return containerLocation;
}

struct ItemInContainer
{
	Vector3 position;
	Vector2 w2s;
	float offset;
	std::wstring name;
	bool inContainer;

	ItemInContainer(const std::wstring& str, Vector3 vec, Vector2 world2screen, 
		float addition, bool isInContainer)
	{
		position = vec;
		w2s = world2screen;
		name = str;
		offset = addition;
		inContainer = isInContainer;
	}
};

struct Item
{
	Vector3 position;
	Vector2 w2s;
	float offset;
	float distance;
	std::wstring name;

	Item(const std::wstring& str, Vector3 vec, Vector2 world2screen, 
		float addition, float dist)
	{
		position = vec;
		w2s = world2screen;
		name = str;
		offset = addition;
		distance = dist;
	}
};

std::vector<ItemInContainer> itemsInContainers;
std::vector<Item> itemInWorld;

void CFeatures::UpdateLoot(uint64_t m_GameWorld)
{
	const auto unity_list = Memory::Read<uintptr_t>(m_GameWorld + 0x100);

	if (!Memory::IsAddressValid(unity_list) || !unity_list)
		return;

	const auto LootArray = Memory::Read<uintptr_t>(unity_list + 0x10);

	const auto LootCount = Memory::Read<uint32_t>(unity_list + 0x18);

	for (unsigned int i = 0; i < LootCount; i++)
	{
		auto lootObject = Memory::Read<uintptr_t>(LootArray + (i * 0x8) + 0x20); // object

		if (!Memory::IsAddressValid(lootObject) || !lootObject)
			continue;

		uintptr_t lootProfile = Memory::Read<uintptr_t>(lootObject + 0x10); // WorldInteractiveObject (?)

		if (!Memory::IsAddressValid(lootProfile) || !lootProfile)
			continue;

		uintptr_t LootableContainer = Memory::Read<uintptr_t>(lootProfile + 0x28); // EFT.Interactive.LootableContainer

		if (!Memory::IsAddressValid(LootableContainer) || !LootableContainer)
			continue;

		uintptr_t InteractedPlayer = Memory::Read<uintptr_t>(LootableContainer + 0x78); // iplayer_0

		uintptr_t lootInteractItem = Memory::Read<uintptr_t>(LootableContainer + (InteractedPlayer == 0 ? 0xB0 : 0xB8)); ////EFT.Interactive.LootableContainer-><InteractingPlayer>

		if (InteractedPlayer == 0)
		{
			uintptr_t lootItemTemplate = Memory::Read<uintptr_t>(lootInteractItem + 0x40);

			if (!Memory::IsAddressValid(lootItemTemplate) || !lootItemTemplate)
				continue;

			auto lootPosition = GetObjectLocation(lootObject);

			if (lootPosition.Zero())
				continue;

			auto lootDistance = local_player->GetCameraPosition().Distance(lootPosition);

			if (lootDistance > plusminus::ui::get_float("item distance"))
				continue;

			uintptr_t templateName = Memory::Read<uintptr_t>(lootItemTemplate + 0x18);
			if (!Memory::IsAddressValid(templateName) || !templateName)
				continue;

			std::wstring name = reinterpret_cast<wchar_t*>(templateName + 0x14);

			if (name.empty())
				continue;

			Vector2 lootPosition2D = Core::m_Camera->WorldToScreen(lootPosition);

			if (lootPosition2D.zero())
				continue;

			itemInWorld.emplace_back(name, lootPosition, lootPosition2D, 0, lootDistance);
			continue;
		}

		if (lootInteractItem != 0)
			continue;

		uintptr_t ItemOwner = Memory::Read<uintptr_t>(LootableContainer + 0x128);//EFT.Interactive.LootableContainer->ItemOwner 0x108

		if (!Memory::IsAddressValid(ItemOwner) || !ItemOwner)
			continue;

		uintptr_t lootContainer = Memory::Read<uintptr_t>(ItemOwner + 0xB8); // TraderControllerClass->item_0 

		if (!Memory::IsAddressValid(lootContainer) || !lootContainer)
			continue;

		// StashGridClass Array
		uintptr_t lootGrids = Memory::Read<uintptr_t>(lootContainer + 0x78); // lootcontaineritemclass (Compounditem)-> Grids

		if (!Memory::IsAddressValid(lootGrids) || !lootGrids)
			continue;

		auto containerPosition = GetObjectLocation(lootObject);

		if (containerPosition.Zero())
			continue;

		auto containterDistance = local_player->GetCameraPosition().Distance(containerPosition);

		if (containterDistance > plusminus::ui::get_float("item distance"))
			continue;

		uintptr_t lootGrid = Memory::Read<uintptr_t>(lootGrids + 0x20); // Grid

		if (!Memory::IsAddressValid(lootGrid) || !lootGrid)
			continue;

		uintptr_t lootDict = Memory::Read<uintptr_t>(lootGrid + 0x30); //0x40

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

		Vector2 containerPosition2D = Core::m_Camera->WorldToScreen(containerPosition);

		if (containerPosition2D.zero())
			continue;

		float add_y = 0;

		for (int j = 0; j < lootEntryCount; j++)
		{
			uintptr_t lootItem = Memory::Read<uintptr_t>(lootEntries + (0x28 + (j * 0x18)));
			uintptr_t lootItemTemplate = Memory::Read<uintptr_t>(lootItem + 0x40);

			if (!Memory::IsAddressValid(lootItemTemplate) || !lootItemTemplate)
				continue;

			uintptr_t templateName = Memory::Read<uintptr_t>(lootItemTemplate + 0x18);
			std::wstring name = reinterpret_cast<wchar_t*>(templateName + 0x14);

			if (name.empty())
				continue;

			itemsInContainers.emplace_back(name, containerPosition, containerPosition2D, add_y, lootEntryCount > 1);

			add_y += 13.f;
		}
	}

	std::ranges::sort(itemsInContainers, 
		[](const ItemInContainer& first, const ItemInContainer& second) { return first.position.x < second.position.x; });
}

void CFeatures::ContainerESP()
{
	const auto color = plusminus::ui::get_color("containers");

	for (size_t i = 0; i < itemsInContainers.size(); i++)
	{
		auto& item = itemsInContainers.at(i);

		if (i > 0 && !item.inContainer)
		{
			const auto& prev_item = itemsInContainers.at(i - 1);
			if (prev_item.position.Near(item.position, 1.f) && prev_item.w2s.Near(item.w2s, 1.f))
				item.offset += prev_item.offset + 13.f;
		}

		CRender::text({ item.w2s.x, item.w2s.y + item.offset }, color, 12.f, true, true, item.name);
	}

	itemsInContainers.clear();
	itemsInContainers.shrink_to_fit();
}

void CFeatures::LootESP()
{
	const auto color = plusminus::ui::get_color("dropped");

	for (const auto& item : itemInWorld)
	{
		CRender::text({ item.w2s.x, item.w2s.y }, color, 10.f, true, true, item.name);
	}

	itemInWorld.clear();
	itemInWorld.shrink_to_fit();
}