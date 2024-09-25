#include "Features.hpp"

#include "Core/Core.hpp"
#include "Menu/ui.hpp"
#include "SDK/Unity.hpp"
#include "SDK/EFT/structs.hpp"

struct ESPInfo
{
	Player* player;
	std::wstring name;
	std::wstring weapon;
	uint32_t price;
	Vector2 boundbox;
};

static Player* GetLocalPlayer(LocalGameWorld* m_LocalGameWorld)
{
	List<Player>* online_users = m_LocalGameWorld->RegisteredPlayers();

	auto playerList = online_users->listBase;
	int playerCount = online_users->itemCount;

	if (playerCount <= 0 || !playerList)
		return nullptr;

	for (int i = 0; i < playerCount; i++)
	{
		Player* player = playerList->entries[i];
		if (player->IsLocal())
		{
			return player;
		}
	}

	return nullptr;
}

void CFeatures::loop()
{
	Unity::displayWidth = Global::screen_size.x;
	Unity::displayHeight = Global::screen_size.y;

	Core::m_Camera = Core::GetMainCamera();

	if (!Core::m_Camera)
		return;

	Core::m_GOM = Core::GetObjectManager();

	if (!Core::m_GOM)
		return;

	auto active_objects = Memory::ReadCopy<std::array<uint64_t, 2>>(reinterpret_cast<uint64_t>(Core::m_GOM) + offsetof(GameObjectManager, lastActiveObject));

	if (!active_objects[0] || !active_objects[1])
		return;

	if (!active_objects[0] || !active_objects[1])
		return;

	auto m_GameWorld = Core::GetObjectFromList(active_objects[1], active_objects[0], ("GameWorld"));

	if (!m_GameWorld)
		return;

	uintptr_t ptr = Memory::Read<uintptr_t>((uintptr_t)m_GameWorld + 0x30);

	if (!ptr)
		return;

	ptr = Memory::Read<uintptr_t>(ptr + 0x18);

	if (!ptr)
		return;

	LocalGameWorld* m_LocalGameWorld = Memory::Read<LocalGameWorld*>(ptr + 0x28);

	if (!m_LocalGameWorld)
		return;

	auto tagged_objects = Memory::ReadCopy<std::array<uint64_t, 2>>(reinterpret_cast<uint64_t>(Core::m_GOM) + offsetof(GameObjectManager, lastTaggedObject));

	if (!tagged_objects[0] || !tagged_objects[1])
		return;

	if (!tagged_objects[0] || !tagged_objects[1])
		return;

	auto m_FPSCameras = Core::GetObjectFromList(tagged_objects[1], tagged_objects[0], ("FPS Camera"));

	if (!m_FPSCameras)
		return;

	uint64_t m_FPSCamera = m_FPSCameras;

	uintptr_t fps_ptr = Memory::Read<uintptr_t>(m_FPSCamera + 0x30);

	if (!fps_ptr)
		return;

	uintptr_t fps_ptr2 = Memory::Read<uintptr_t>(fps_ptr + 0x18);

	if (!fps_ptr2)
		return;

	Core::m_FPSCamera = fps_ptr2;

	local_player = GetLocalPlayer(m_LocalGameWorld);

	if (!local_player)
		return;

	List<Player>* onlineUsers = m_LocalGameWorld->RegisteredPlayers();

	if (!onlineUsers)
		return;

	auto playerList = onlineUsers->listBase;
	int playerCount = onlineUsers->itemCount;

	if (playerCount <= 0 || !playerList)
		return;

	auto CameraPosition = local_player->GetCameraPosition();

	if (CameraPosition.Zero())
		return;

	std::wstring playercountstr(L"PLY: ");
	playercountstr.append(std::to_wstring(playerCount));
	CRender::text(Vector2(10, 10), Color4(155, 155, 255), 12.f, false, true, playercountstr);


	for (int i = 0; i < playerCount; i++)
	{
		Player* player = playerList->entries[i];

		if (!player)
			continue;

		const auto distance = player->GetDistance();

		if (player == local_player || distance > plusminus::ui::get_float("max distance"))
			continue;

		auto FootPos3D = player->GetHumanBonePosition(HumanBoneType::ROOT);

		if (FootPos3D.zero())
			continue;

		auto FootPos = player->GetHumanBonePosition(HumanBoneType::ROOT);

		if (FootPos.zero())
			continue;

		auto HeadPos = player->GetHumanBonePosition(HumanBoneType::HEAD);

		if (HeadPos.zero())
			continue;

		if (plusminus::ui::get_bool("aimbot"))
		{
			if (GetAsyncKeyState(plusminus::ui::get_keybind("aimbot key")))
			{
				aimbot();
				update_target(player);
			}
			else target_player = nullptr;
		}

		if (plusminus::ui::get_bool("players"))
		{
			visuals(player);
		}
	}

	//temporary, move it to cpp file for misc functions
	if (plusminus::ui::get_bool("adjust stamina"))
	{
		adjust_stamina();
	}

	if (plusminus::ui::get_bool("no sway"))
	{
		no_sway();
	}

	if (plusminus::ui::get_bool("containers") || plusminus::ui::get_bool("dropped"))
	{
		UpdateLoot(reinterpret_cast<uint64_t>(m_LocalGameWorld));
	}

	if (plusminus::ui::get_bool("containers"))
	{
		ContainerESP();
	}

	if (plusminus::ui::get_bool("dropped"))
	{
		LootESP();
	}
}
