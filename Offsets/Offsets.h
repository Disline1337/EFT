#pragma once

namespace Offsets
{
	namespace Camera
	{
		inline uintptr_t get_main = 0x930040;
		inline uintptr_t WorldToScreenPoint_Injected = 0x92D680;
	}

	namespace Component
	{
		inline uintptr_t get_transform = 0x93AB10;
	}

	namespace Transform
	{
		inline uintptr_t get_rotation_Inj = 0x999F60;
		inline uintptr_t get_position_Inj = 0x999E80;
	}

	namespace GClass2430
	{
		inline uintptr_t dictionary_1;
	}

	namespace PlayerBones
	{
		inline uintptr_t BodyTransform;
		inline uintptr_t Head; // BifacialTransform
		inline uintptr_t Neck; // Transform
		inline uintptr_t Spine1;
		inline uintptr_t LeftShoulder;
		inline uintptr_t RightShoulder;
		inline uintptr_t Ribcage;
		inline uintptr_t LeftThigh2;
		inline uintptr_t RightThigh2;
		inline uintptr_t WeaponRoot;
		inline uintptr_t Body;
		inline uintptr_t Fireport;
		inline uintptr_t Pelvis; // BifacialTransform
		inline uintptr_t LeftThigh1; // BifacialTransform
		inline uintptr_t RightThigh1; // BifacialTransform
		inline uintptr_t Spine; // BifacialTransform
		inline uintptr_t LootRaycastOrigin; // Transform
	}

	namespace Time
	{
		inline uintptr_t set_timeScale;
	}

	namespace PlayerSpring
	{
		inline uintptr_t Fireport;
	}

	namespace WeaponTemplate
	{
		inline uintptr_t defAmmoTemplate;
	}

	namespace Player
	{
		inline uintptr_t IsYourPlayer;
		inline uintptr_t ProceduralWeaponAnimation;
		inline uintptr_t Physical;
		inline uintptr_t playerBody;
		inline uintptr_t PlayerBones;
		inline uintptr_t Profile;
		inline uintptr_t HealthController;
		inline uintptr_t HandsController;
		inline uintptr_t CharacterController;
		inline uintptr_t MovementContext;
		inline uintptr_t CompositeDisposable;
	}

	namespace ClientLocalGameWorld
	{
		inline uintptr_t RegisteredPlayers;
		inline uintptr_t AllAlivePlayersList;
	}

	namespace ProceduralWeaponAnimation
	{
		inline uintptr_t FirearmController;
		inline uintptr_t shotDirection;
		inline uintptr_t Shootingg;

		inline uintptr_t AimSwayMax;
		inline uintptr_t AimSwayMin;
		inline uintptr_t _aimSwayStrength;
		inline uintptr_t _aimSwayDirection;
		inline uintptr_t _swayStrength;
		inline uintptr_t _swayFactor;
	}

	namespace ShotEffector
	{
		inline uintptr_t _mainWeaponInHands;
	}

	namespace LogicInventory
	{
		namespace Weapon
		{
			inline uintptr_t itemTemplate;
		}
	}

	namespace GameWorld
	{
		inline uintptr_t LootList;
	}

	namespace BattleUIPanel
	{
		inline uintptr_t _battleUiPanelExitTrigger;
	}
}
