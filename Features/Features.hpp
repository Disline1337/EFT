#pragma once
#include "SDK/EFT/structs.hpp"

struct ESPInfo;

class CFeatures
{
	static void aimbot();
	static void visuals(Player* player);
	static void update_target(Player* player);
	static void LootESP();
	static void UpdateLoot(uint64_t m_GameWorld);
	static void ContainerESP();
	static void adjust_stamina();
	static void no_sway();

	std::vector<ESPInfo> players;

	static Player* target_player;
	static Player* local_player;
public:
	static void loop();
};
