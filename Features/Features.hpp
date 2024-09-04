#pragma once
#include "SDK/EFT/structs.hpp"

class CFeatures
{
	static void aimbot();
	static void visuals(Player* player);
	static void update_target(Vector3 playerPos, Player* player);
	static void LootESP(uint64_t m_GameWorld);
	static void ContainerESP(uint64_t m_GameWorld);

	static Player* target_player;
	static Player* local_player;
public:
	static void loop();
};
