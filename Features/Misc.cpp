#include "Features.hpp"

void CFeatures::adjust_stamina()
{
	const auto physical = local_player->GetPhysical();
	const auto body_stamina = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(physical) + 0x38);
	const auto hand_stamina = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(physical) + 0x40);
	const auto oxygen = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(physical) + 0x48);
	static float maxStamina = 110;

	const auto curr_body = Memory::Read<float>(body_stamina + 0x48);
	const auto curr_hand = Memory::Read<float>(body_stamina + 0x48);
	const auto curr_oxygen = Memory::Read<float>(oxygen + 0x48);
	const auto current_stamina = (curr_body + curr_hand + curr_oxygen) / 3.f;
	maxStamina = max(current_stamina, maxStamina);

	Memory::Write<float>(body_stamina + 0x48, maxStamina);
	Memory::Write<float>(hand_stamina + 0x48, maxStamina);
	Memory::Write<float>(oxygen + 0x48, maxStamina);
}

void CFeatures::no_sway()
{
	const auto physical = local_player->GetPhysical();

	Memory::Write(reinterpret_cast<uint64_t>(physical) + 0x280, Vector3(0.f, 0.f, 0.f));
	Memory::Write(reinterpret_cast<uint64_t>(physical) + 0x28C, Vector3(0.f, 0.f, 0.f));

	Memory::Write(reinterpret_cast<uint64_t>(physical) + 0x2A4, 0.1f);
	Memory::Write(reinterpret_cast<uint64_t>(physical) + 0x2A8, Vector3(0.f, 0.f, 0.f));
	Memory::Write(reinterpret_cast<uint64_t>(physical) + 0x394, 0.1f);
	Memory::Write(reinterpret_cast<uint64_t>(physical) + 0x3DC, 0.1f);
}