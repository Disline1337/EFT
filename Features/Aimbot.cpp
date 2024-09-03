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

double GetCrossDistance(double x1, double y1, double x2, double y2)
{
	return sqrtf(powf((float)(x1 - x2), (float)(2)) + powf((float)(y1 - y2), (float)2));
}

Player* GetClosestPlayerToCrossHair(Vector3 playerPos, float& maxDistance, Player* entity)
{
	if (entity)
	{
		float crossDistance = GetCrossDistance(playerPos.x, playerPos.y, Global::screen_center.x, Global::screen_center.y);

		if (crossDistance < maxDistance)
		{
			const auto aimbot_fov = plusminus::ui::get_float("aimbot fov");
			if (playerPos.x <= (Global::screen_center.x + aimbot_fov) &&
				playerPos.x >= (Global::screen_center.x - aimbot_fov) &&
				playerPos.y <= (Global::screen_center.y + aimbot_fov) &&
				playerPos.y >= (Global::screen_center.y - aimbot_fov))
			{
				maxDistance = crossDistance;

				return entity;
			}

			return nullptr;
		}
	}

	return nullptr;
}

Player* GetPlayerByFOV(Vector3 CameraPosition, Player* PlayerEntity, float& max)
{
	if (!PlayerEntity)
		return nullptr;

	if (CameraPosition.Zero())
		return nullptr;

	auto BonePos = PlayerEntity->GetBonePosition(GetPlayerBone());

	if (BonePos.Zero())
		return nullptr;

	auto ClosestPlayer = GetClosestPlayerToCrossHair(BonePos, max, PlayerEntity);

	if (ClosestPlayer)
		return ClosestPlayer;

	return nullptr;
}


void CFeatures::update_target(Vector3 playerPos, Player* player)
{
	auto fl = plusminus::ui::get_float("aimbot fov");
	target_player = GetPlayerByFOV(playerPos, player, fl);
}

constexpr auto m_pi = std::numbers::pi_v<float>;
//constexpr auto m_radip = 57.295779513082f;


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

	if (aimAngle.Zero())
		return;

	aimAngle.normalize();
	localMovement->rotation.x = aimAngle.y;
	localMovement->rotation.y = aimAngle.x;
}