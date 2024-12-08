#include "Domain.hpp"
#include <Offsets/Offsets.h>

Mono_Domain* CDomain::Root = nullptr;
Mono_Assembly* CDomain::AssembledCSharp = nullptr;
Mono_Assembly* CDomain::AssembledCoreModule = nullptr;
Mono_Image* CDomain::AssemblyCSharp = nullptr;
Mono_Image* CDomain::Core = nullptr;

bool CDomain::Attach()
{
	Root = Mono_Domain::GetRootDomain();
	if (!Root)
		return false;
	Root->AttachThread();

	CLogger::Log("[%s] Thread attached", __FUNCTION__);

	AssembledCSharp = Root->OpenAssembly("Assembly-CSharp");
	AssembledCoreModule = Root->OpenAssembly("UnityEngine.CoreModule");
	if (!AssembledCSharp || !AssembledCoreModule)
		return false;

	CLogger::Log("[%s] AssembledCSharp: %p || AssembledCoreModule: %p", __FUNCTION__, AssembledCSharp, AssembledCoreModule);

	AssemblyCSharp = AssembledCSharp->GetImage();
	Core = AssembledCoreModule->GetImage();
	if (!AssemblyCSharp || !Core)
		return false;

	CLogger::Log("[%s] AssemblyCSharp: %p || UnityEngine.Core: %p", __FUNCTION__, AssembledCSharp, AssembledCoreModule);

	return true;
}

void CDomain::Dump()
{
	if (const auto PlayerBones = AssemblyCSharp->GetClassFromName("", "PlayerBones")) {
		Offsets::PlayerBones::BodyTransform = PlayerBones->GetFieldOffsetByName("BodyTransform");
		Offsets::PlayerBones::Head = PlayerBones->GetFieldOffsetByName("Head");
		Offsets::PlayerBones::Neck = PlayerBones->GetFieldOffsetByName("Neck");
		Offsets::PlayerBones::Spine1 = PlayerBones->GetFieldOffsetByName("Spine1");
		Offsets::PlayerBones::LeftShoulder = PlayerBones->GetFieldOffsetByName("LeftShoulder");
		Offsets::PlayerBones::RightShoulder = PlayerBones->GetFieldOffsetByName("RightShoulder");
		Offsets::PlayerBones::Ribcage = PlayerBones->GetFieldOffsetByName("Ribcage");
		Offsets::PlayerBones::LeftThigh2 = PlayerBones->GetFieldOffsetByName("LeftThigh2");
		Offsets::PlayerBones::RightThigh2 = PlayerBones->GetFieldOffsetByName("RightThigh2");
		Offsets::PlayerBones::WeaponRoot = PlayerBones->GetFieldOffsetByName("WeaponRoot");
		Offsets::PlayerBones::Body = PlayerBones->GetFieldOffsetByName("BodyTransform");
		Offsets::PlayerBones::Fireport = PlayerBones->GetFieldOffsetByName("Fireport");
		Offsets::PlayerBones::Pelvis = PlayerBones->GetFieldOffsetByName("Pelvis");
		Offsets::PlayerBones::LeftThigh1 = PlayerBones->GetFieldOffsetByName("LeftThigh1");
		Offsets::PlayerBones::RightThigh1 = PlayerBones->GetFieldOffsetByName("RightThigh1");
		Offsets::PlayerBones::Spine = PlayerBones->GetFieldOffsetByName("Spine1");
		Offsets::PlayerBones::LootRaycastOrigin = PlayerBones->GetFieldOffsetByName("LootRaycastOrigin");
	}

	if (const auto EFTPlayer = AssemblyCSharp->GetClassFromName("EFT", "Player")) {
		Offsets::Player::IsYourPlayer = EFTPlayer->GetFieldOffsetByName("<IsYourPlayer>k__BackingField");
		Offsets::Player::ProceduralWeaponAnimation = EFTPlayer->GetFieldOffsetByName("<ProceduralWeaponAnimation>k__BackingField");
		Offsets::Player::Physical = EFTPlayer->GetFieldOffsetByName("Physical");
		Offsets::Player::playerBody = EFTPlayer->GetFieldOffsetByName("_playerBody");
		Offsets::Player::PlayerBones = EFTPlayer->GetFieldOffsetByName("<PlayerBones>k__BackingField");
		Offsets::Player::Profile = EFTPlayer->GetFieldOffsetByName("<Profile>k__BackingField");
		Offsets::Player::HealthController = EFTPlayer->GetFieldOffsetByName("_healthController");
		Offsets::Player::HandsController = EFTPlayer->GetFieldOffsetByName("_handsController");
		Offsets::Player::CharacterController = EFTPlayer->GetFieldOffsetByName("_characterController");
		Offsets::Player::MovementContext = EFTPlayer->GetFieldOffsetByName("<MovementContext>k__BackingField");
		Offsets::Player::CompositeDisposable = EFTPlayer->GetFieldOffsetByName("CompositeDisposable");
		Offsets::Player::Physical = EFTPlayer->GetFieldOffsetByName("Physical");
	}

	if (const auto ClientLocalGameWorld = AssemblyCSharp->GetClassFromName("", "ClientLocalGameWorld")) {
		Offsets::ClientLocalGameWorld::RegisteredPlayers = ClientLocalGameWorld->GetFieldOffsetByName("RegisteredPlayers");
		Offsets::ClientLocalGameWorld::AllAlivePlayersList = ClientLocalGameWorld->GetFieldOffsetByName("AllAlivePlayersList");
	}

	if (const auto ProceduralWeaponAnimation = AssemblyCSharp->GetClassFromName("EFT.Animations", "ProceduralWeaponAnimation")) {
		Offsets::ProceduralWeaponAnimation::FirearmController = ProceduralWeaponAnimation->GetFieldOffsetByName("_firearmController");
		Offsets::ProceduralWeaponAnimation::shotDirection = ProceduralWeaponAnimation->GetFieldOffsetByName("_shotDirection");
		Offsets::ProceduralWeaponAnimation::Shootingg = ProceduralWeaponAnimation->GetFieldOffsetByName("Shootingg");

		Offsets::ProceduralWeaponAnimation::AimSwayMax = ProceduralWeaponAnimation->GetFieldOffsetByName("AimSwayMax");
		Offsets::ProceduralWeaponAnimation::AimSwayMin = ProceduralWeaponAnimation->GetFieldOffsetByName("AimSwayMin");
		Offsets::ProceduralWeaponAnimation::_aimSwayStrength = ProceduralWeaponAnimation->GetFieldOffsetByName("_aimSwayStrength");
		Offsets::ProceduralWeaponAnimation::_aimSwayDirection = ProceduralWeaponAnimation->GetFieldOffsetByName("_aimSwayDirection");
		Offsets::ProceduralWeaponAnimation::_swayStrength = ProceduralWeaponAnimation->GetFieldOffsetByName("_swayStrength");
		Offsets::ProceduralWeaponAnimation::_swayFactor = ProceduralWeaponAnimation->GetFieldOffsetByName("_swayFactor");
	}

	if (const auto GameWorld = AssemblyCSharp->GetClassFromName("EFT", "GameWorld"))
	{
		Offsets::GameWorld::LootList = GameWorld->GetFieldOffsetByName("LootList");
	}

	if (const auto PanelDeath = AssemblyCSharp->GetClassFromName("EFT.UI", "BattleUIPanelDeath"))
	{
		Offsets::BattleUIPanel::_battleUiPanelExitTrigger = PanelDeath->GetFieldOffsetByName("_battleUiPanelExitTrigger");
	}

	if (const auto Weapon = AssemblyCSharp->GetClassFromName("", "ShotEffector"))
	{
		Offsets::ShotEffector::_mainWeaponInHands = Weapon->GetFieldOffsetByName("_mainWeaponInHands");
	}

	if (const auto InventoryLogic = AssemblyCSharp->GetClassFromName("EFT.InventoryLogic", "Weapon"))
	{
		Offsets::LogicInventory::Weapon::itemTemplate = InventoryLogic->GetFieldOffsetByName("<Template>k__BackingField");
	}

	if (const auto PlayerSpring = AssemblyCSharp->GetClassFromName("EFT.Animations", "PlayerSpring"))
	{
		Offsets::PlayerSpring::Fireport = PlayerSpring->GetFieldOffsetByName("Fireport");
	}
}
