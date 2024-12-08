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
	const auto pwa = local_player->GetProceduralWeaponAnimation();

	Memory::Write(reinterpret_cast<uint64_t>(pwa) + Offsets::ProceduralWeaponAnimation::AimSwayMax, Vector3(0.f, 0.f, 0.f)); // AimSwayMax
	Memory::Write(reinterpret_cast<uint64_t>(pwa) + Offsets::ProceduralWeaponAnimation::AimSwayMin, Vector3(0.f, 0.f, 0.f)); // AimSwayMin

	Memory::Write(reinterpret_cast<uint64_t>(pwa) + Offsets::ProceduralWeaponAnimation::_aimSwayStrength, 0.1f); // _aimSwayStrength
	Memory::Write(reinterpret_cast<uint64_t>(pwa) + Offsets::ProceduralWeaponAnimation::_aimSwayDirection, Vector3(0.f, 0.f, 0.f)); // _aimSwayDirection
	Memory::Write(reinterpret_cast<uint64_t>(pwa) + Offsets::ProceduralWeaponAnimation::_swayStrength, 0.1f); // _swayStrength
	Memory::Write(reinterpret_cast<uint64_t>(pwa) + Offsets::ProceduralWeaponAnimation::_swayFactor, 0.1f); // _swayFactor
}