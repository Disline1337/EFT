#include "Features.hpp"
#include "Global.h"
#include "Core/Core.hpp"
#include "Menu/ui.hpp"
#include <numbers>
#include <immintrin.h>

Player* CFeatures::target_player = nullptr;
Player* CFeatures::local_player = nullptr;

static HumanBoneType GetHumanBone()
{
	switch (plusminus::ui::get_combobox("aim bone"))
	{
	case 0:
		return HumanBoneType::HEAD;
	case 1:
		return HumanBoneType::NECK;
	case 2:
		return HumanBoneType::SPINE;
	case 3:
		return HumanBoneType::PELVIS;
	}
	return HumanBoneType::HEAD;
}

static PlayerBoneType GetPlayerBone()
{
	switch (plusminus::ui::get_combobox("aim bone"))
	{
	case 0:
		return PlayerBoneType::Head;
	case 1:
		return PlayerBoneType::Neck;
	case 2:
		return PlayerBoneType::Ribcage;
	case 3:
		return PlayerBoneType::Pelvis;
	}
	return PlayerBoneType::Head;
}

void CFeatures::update_target(Player* player)
{
	const auto bone_pos = player->GetBonePosition3D(GetPlayerBone());
	const auto transformed = Core::m_Camera->WorldToScreen(bone_pos);

	if (transformed.zero())
		return;

	const float length = Global::screen_center.distance(transformed);
	if (length < plusminus::ui::get_float("aimbot fov"))
	{
		if (!target_player)
			target_player = player;
		else
		{
			const auto target_pos = target_player->GetBonePosition3D(GetPlayerBone());
			const auto target_transformed = Core::m_Camera->WorldToScreen(target_pos);
			if (target_transformed.zero())
				return;
			if (length < Global::screen_center.distance(target_transformed))
				target_player = player;
		}
	}
}

constexpr auto m_pi = std::numbers::pi_v<float>;

#define RAD2DEG(x) ((float)(x) * (float)(180.f / m_pi))
#define DEG2RAD(x) ((float)(x) * (float)(m_pi / 180.f))

inline Vector2 CalcAngle(const Vector3& Src, const Vector3& Dst) {
	const Vector3 dir = Src - Dst;

	return { RAD2DEG(asin(dir.y / dir.length())), RAD2DEG(-atan2(dir.x, -dir.z)) };
}

void CFeatures::aimbot()
{
	if (!local_player || !target_player)
		return;

	auto localMovement = local_player->GetMovementContext();

	if (!Memory::IsAddressValid(localMovement) || !localMovement)
		return;

	auto WeaponAnimation = local_player->GetProceduralWeaponAnimation();

	if (!Memory::IsAddressValid(WeaponAnimation) || !WeaponAnimation)
		return;

	auto HandsContainer = WeaponAnimation->GetHandsContainer();

	if (!Memory::IsAddressValid(HandsContainer) || !HandsContainer)
		return;

	auto FireportTransform = HandsContainer->Fireport();

	if (!Memory::IsAddressValid(FireportTransform) || !FireportTransform)
		return;

	auto FireportPos = Vector3();

	FireportTransform->Position(&FireportPos);

	if (FireportPos.Zero())
		return;

	auto HeadPos3D = target_player->GetHumanBonePosition3D(GetHumanBone());

	if (HeadPos3D.Zero())
		return;

	Vector2 aimAngle = CalcAngle(FireportPos, HeadPos3D);

	if (aimAngle.zero())
		return;

	aimAngle.normalize();
	localMovement->rotation.x = aimAngle.y;
	localMovement->rotation.y = aimAngle.x;
}