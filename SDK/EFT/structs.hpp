#pragma once
#include "Memory/Memory.hpp"
#include "Offsets/Offsets.h"
#include "SDK/Unity.hpp"
#include "SDK/Vector.h"

struct Player;

struct Transform
{
    void Position(Vector3* vec);
    void Rotation(Vector3* vec);
};

struct Component
{
    Transform* GetComponentTransform();
};

struct Camera : public Component
{
    Vector3 WorldToScreenPoint(Vector3* WorldPos);
    Vector3 WorldToScreen(Vector3 WorldPos);
};

class UnityString
{
public:
    char pad_0000[0x10];
    int32_t size;
    char pad_0018[0x14];
    wchar_t base[256];
};

struct LocalGameWorld
{
    List<Player>* RegisteredPlayers()
    {
        //AllAlivePlayersList
        //RegisteredPlayers
        return Memory::Read<List<Player>*>((uintptr_t)this + Offsets::ClientLocalGameWorld::RegisteredPlayers);	// 0x80 - Registered, 0xA0 - All
    }
};

struct BifacialTransform : Component
{
    Transform* Original()
    {
        return Memory::Read<Transform*>((uintptr_t)this + 0x10);
    }
};

enum HumanBoneType : int32_t
{
    ROOT = 0,

    R_PELVIS = 20,
    R_KNEE = 22,
    R_FOOT = 23,

    R_HAND0 = 111,
    R_HAND1 = 112,
    R_HAND2 = 113,
    R_HAND3 = 114,

    L_PELVIS = 15,
    L_KNEE = 17,
    L_FOOT = 18,

    L_HAND0 = 90,
    L_HAND1 = 91,
    L_HAND2 = 92,
    L_HAND3 = 93,

    SPINE = 36,
    PELVIS = 29,

    NECK = 132,
    HEAD = 133,
    NECK_MODEL = 228
};

enum PlayerBoneType : int32_t
{
    Head,
    Neck,
    LeftShoulder,
    RightShoulder,
    Ribcage = 4,
    LeftThigh2,
    RightThigh2,
    WeaponRoot,
    Body,
    Fireport,
    Pelvis,
    LeftThigh1,
    RightThigh1,
    Spine1,
    Spine
};

struct PlayerBones
{
    BifacialTransform* BodyTransform()
    {
        return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::BodyTransform);
    }

    BifacialTransform* Head()
    {
        return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Head);
    }

    Transform* Neck()
    {
        return Memory::Read<Transform*>((uintptr_t)this + Offsets::PlayerBones::Neck);
    }

    Transform* LootRaycastOrigin()
    {
        return Memory::Read<Transform*>((uintptr_t)this + Offsets::PlayerBones::LootRaycastOrigin);
    }

    void SetLootRaycast(Transform* lootTransform)
    {
        Memory::Write<Transform*>((uintptr_t)this + Offsets::PlayerBones::LootRaycastOrigin, lootTransform);
    }

    Transform* Spine1()
    {
        return Memory::Read<Transform*>((uintptr_t)this + Offsets::PlayerBones::Spine1);
    }

    BifacialTransform* GetBoneByType(PlayerBoneType type)
    {
        switch (type)
        {
        case PlayerBoneType::Head:          return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Head);//Head : EFT.BifacialTransform
        case PlayerBoneType::LeftShoulder:  return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::LeftShoulder);
        case PlayerBoneType::RightShoulder: return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::RightShoulder);
        case PlayerBoneType::Ribcage:       return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Ribcage);
        case PlayerBoneType::LeftThigh2:    return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::LeftThigh2);
        case PlayerBoneType::RightThigh2:   return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::RightThigh2);
        case PlayerBoneType::WeaponRoot:    return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::WeaponRoot);
        case PlayerBoneType::Body:          return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Body);
        case PlayerBoneType::Fireport:      return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Fireport);
        case PlayerBoneType::Pelvis:        return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Pelvis);
        case PlayerBoneType::LeftThigh1:    return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::LeftThigh1);
        case PlayerBoneType::RightThigh1:   return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::RightThigh1);
        case PlayerBoneType::Spine:         return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Spine);

        default:
            return Memory::Read<BifacialTransform*>((uintptr_t)this + Offsets::PlayerBones::Ribcage);
        }
    }
};

struct BoneArray
{
    char pad_0000[8];
};

struct BoneListner
{
    BoneArray* GetBoneArray()
    {
        return Memory::Read<BoneArray*>((uintptr_t)this + 0x10);
    }
};

struct Skeleton
{
    //namespace Diz.Skinning
    //class Skeleton
    List<Transform>* Values()
    {
        return Memory::Read<List<Transform>*>((uintptr_t)this + 0x28);
    }

    BoneListner* GetBoneListner()
    {
        return Memory::Read<BoneListner*>((uintptr_t)this + 0x28);
    }
};

struct PlayerBody
{
    Skeleton* GetSkeletonRootJoint()
    {
        return Memory::Read<Skeleton*>((uintptr_t)this + 0x28);
    }
    //void GearChams()
    //{
    //    if (!this)
    //        return;
    //    uint64_t SlotViews = Memory::Read<uint64_t>(reinterpret_cast<uint64_t>(this) + 0x50);

    //    if (!SlotViews)
    //        return;

    //    uint64_t SlotViewsList = Memory::Read<uint64_t>(SlotViews + 0x18);

    //    if (!SlotViewsList)
    //        return;

    //    uint64_t pList = Memory::Read<uint64_t>(SlotViewsList + 0x10);

    //    uint32_t SlotViewsListSize = Memory::Read<uint32_t>(SlotViewsList + 0x18);

    //    for (int i = 0; i < SlotViewsListSize; i++)
    //    {
    //        uint64_t pEntry = Memory::Read<uint64_t>(pList + 0x20 + (0x8 * i));

    //        if (!pEntry)
    //            continue;

    //        uint64_t DressesArray = Memory::Read<uint64_t>(pEntry + 0x40);

    //        if (!DressesArray)
    //            continue;

    //        uint32_t DressesArraySize = Memory::Read<uint32_t>(DressesArray + 0x18);

    //        for (int j = 0; j < DressesArraySize; j++)
    //        {
    //            uint64_t DressesEntry = Memory::Read<uint64_t>(DressesArray + 0x20 + (0x8 * j));

    //            if (!DressesEntry)
    //                continue;

    //            uint64_t RendererArray = Memory::Read<uint64_t>(DressesEntry + 0x28);

    //            if (!RendererArray)
    //                continue;

    //            uint32_t RendererArraySize = Memory::Read<uint32_t>(RendererArray + 0x18);

    //            for (int k = 0; k < RendererArraySize; k++)
    //            {
    //                uint64_t RendererEntry = Memory::Read<uint64_t>(RendererArray + 0x20 + (0x8 * k));

    //                if (!RendererEntry)
    //                    continue;

    //                uint64_t pMaterialDict = Memory::Read<uint64_t>(RendererEntry + 0x10);

    //                if (!pMaterialDict)
    //                    continue;

    //                uint32_t MaterialCount = Memory::Read<uint32_t>(pMaterialDict + 0x158);

    //                if (MaterialCount > 0 && MaterialCount < 6 || MaterialCount < 7 || MaterialCount < 8) // rofl
    //                {
    //                    uint64_t MaterialDictionaryBase = Memory::Read<uint64_t>(pMaterialDict + 0x148);

    //                    if (!MaterialDictionaryBase)
    //                        continue;

    //                    for (int l = 0; l < MaterialCount; l++)
    //                        Memory::Write<uint64_t>(MaterialDictionaryBase + (l * 0x50), 0);
    //                }
    //            }
    //        }
    //    }
    //}
};

enum BodyParts : int32_t
{
    BHEAD = 0,
    THORAX,
    STOMACH,
    LEFTARM,
    RIGHTARM,
    LEFTLEG,
    RIGHTLEG,
    NUM_BODY_PARTS
};

//class Health
//{
//public:
//    char pad_0000[0x10];
//    float Health;
//    float HealthMax;
//};
//
//class HealthContainer
//{
//public:
//    char pad_0000[0x10];
//    Health* m_Health;
//};
//
//class BodyPartContainer
//{
//public:
//    HealthContainer* m_BodyPart;
//    char pad_0038[16];
//};
//
//class BodyController
//{
//public:
//    char pad_0000[0x30];
//    BodyPartContainer m_BodyParts[NUM_BODY_PARTS];
//};
//
//class HealthBody
//{
//public:
//    char pad_0000[0x18];
//    BodyController* m_BodyController;
//};
//
//class HealthController
//{
//public:
//    char pad_0000[0x50];
//    HealthBody* m_HealthBody;
//};

class PlayerInfo
{
public:
    char pad_0000[0x10];
    UnityString* m_pPlayerName;
    char pad_0018[0x58];
    int32_t Side;
    int32_t RegistrationDate;
};

class PlayerProfile
{
public:
    char pad_0000[0x28];
    PlayerInfo* m_PlayerInfo;
    __forceinline std::wstring get_name() {
        uintptr_t info = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x28);
        uintptr_t name = Memory::Read<uintptr_t>(info + 0x10);
        auto str = reinterpret_cast<wchar_t*>(name + 0x14);
        return { str };
    }

    bool is_scav()
    {
        const uintptr_t player_info = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x28);
        const uintptr_t account_id = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x18);
        const int registration_date = Memory::Read<int>(player_info + 0x74); //EFT.Player-><Profile>K__BackingField->RegistrationDate 
        return (!registration_date && account_id);
    }

    /*  __forceinline const wchar_t* get_level() {
          uintptr_t get_level = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x0C);
          return (const wchar_t*)get_level;
      }
      bool _killsDeathRate() {
          uintptr_t get_level = Memory::Read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x38);
          return (const wchar_t*)get_level;
      }*/
};

class PlayerSpring
{
public:
    Transform* Fireport()
    {
        return Memory::Read<Transform*>((uintptr_t)this + Offsets::PlayerSpring::Fireport);
    }
};

class MovementContext
{
public:
    char pad_0000[0x254];
    Vector2 movementDirection;
    Vector2 rotation;
    Vector2 previousRotation;
};

class ShotEffector
{
public:
    char pad_0010[0x38];
    Vector2 RecoilStrengthXy;
    char pad_0018[0x40];
    Vector2 RecoilStrengthZ;
    char pad_0020[0x68];
    float Intensity;
};

class BreathEffector
{
public:
    char pad_0000[0xA0];
    bool IsAiming;
    char pad_0091[0xA4];
    float Intensity;
};

class CharacterController
{
public:
    char pad_0020[0xE0];
    Vector3 Velocity;
};

class Physical
{

};

class AmmoTemplate
{
public:
    char pad_0000[0x10];
    UnityString* m_ShortName;
};

class WeaponTemplate
{
public:
    char pad_0000[0x18];
    UnityString* m_ShortName;

    AmmoTemplate* GetAmmoTemplate()
    {
        return Memory::Read<AmmoTemplate*>((uintptr_t)this + Offsets::WeaponTemplate::defAmmoTemplate);
    }
};

class Weapon
{
public:
    WeaponTemplate* GetWeaponTemplate()
    {
        return Memory::Read<WeaponTemplate*>((uintptr_t)this + 0x40);
    }
};

class HandsController
{
public:
    Weapon* GetWeapon()
    {
        return Memory::Read<Weapon*>((uintptr_t)this + 0x60);
    }
};

class FirearmController
{
public:
    Weapon* GetWeapon()
    {
        return Memory::Read<Weapon*>((uintptr_t)this + 0x60);
    }
};

class Shot
{
public:
    bool has_hit_player()
    {
        uintptr_t hitted_collider = Memory::Read<uintptr_t>((uintptr_t)this + 0x38);
        int hit_material_id = Memory::Read<int>(hitted_collider + 0x30);

        return hit_material_id == 2 || hit_material_id == 32 || hit_material_id == 34 || hit_material_id == 35 || hit_material_id == 36;
    }
};
#include <vector>
class BallisticsCalculator
{
public:
    std::vector<Shot*> get_shot_list()
    {
        uintptr_t shot_list = Memory::Read<uintptr_t>((uintptr_t)this + 0x18);

        int count = Memory::Read<int>(shot_list + 0x18);
        uintptr_t list_ptr = Memory::Read<uintptr_t>(shot_list + 0x10);

        std::vector<Shot*> temp{};

        for (int i = 0; i < count; i++)
            temp.push_back(Memory::Read<Shot*>(list_ptr + (0x20 + (i * 8))));

        return temp;
    }
};
class ProceduralWeaponAnimation
{
public:
    char pad_0000[0x28];
    BreathEffector* m_Breath;
    char pad_0010[0x48];
    ShotEffector* m_Shooting;
    char pad_0018[0x100];
    uint32_t mask;
    char pad_0020[0x104];
    Vector3 Sway;

    FirearmController* GetFirearmController()
    {
        return Memory::Read<FirearmController*>((uintptr_t)this + Offsets::ProceduralWeaponAnimation::FirearmController);
    }

    PlayerSpring* GetHandsContainer()
    {
        return Memory::Read<PlayerSpring*>((uintptr_t)this + 0x18); //HandsContainer
    }

    BallisticsCalculator* get_ballistics()
    {
        if (!reinterpret_cast<uintptr_t>(this))
            return {};

        uintptr_t fire_arm_controller = Memory::Read<uintptr_t>((uintptr_t)this + Offsets::ProceduralWeaponAnimation::FirearmController);
        return  Memory::Read<BallisticsCalculator*>(fire_arm_controller + 0x108); //ISharedBallisticsCalculator
    }

    __forceinline std::wstring GetWeaponName() {
        uint64_t weaponId = Memory::ReadChain<uint64_t>((uintptr_t)this,
            { Offsets::ProceduralWeaponAnimation::Shootingg,
                      Offsets::ShotEffector::_mainWeaponInHands,
                      Offsets::LogicInventory::Weapon::itemTemplate });

        uint64_t UnityString = Memory::Read<uint64_t>(weaponId + 0x18);
        const auto str = reinterpret_cast<wchar_t*>(UnityString + 0x14);
        return { str };
    }

    //void shotdetection(Vector3 a1)
    //{
    //    Memory::Write<Vector3>((uintptr_t)this + Offsets::ProceduralWeaponAnimation::shotDirection, a1);
    //}
};

//stamina, oxygen, handsstamina
struct ValueManager
{
    FIELD_PAD(0x48);
    float current;
};

struct Player
{

    /* void set_aspect_ratio(float value) {
         const static auto set_aspect_fn = reinterpret_cast<void(__fastcall*)(void*, float)>(Unity::UnityPlayer + 0x92D660);
         return set_aspect_fn(this, value);
     }*/

    bool IsLocal()
    {
        return Memory::Read<bool>((uintptr_t)this + Offsets::Player::IsYourPlayer);
    }

    void set_time(float time) {
        auto time_class = Memory::Read<uintptr_t>((uintptr_t)this + 0x28);
        if (!time_class)
            return;

        Memory::Write<uintptr_t>(time_class + 0x20, (time / 24.f) * 1000000000000.f);
    };


    Physical* GetPhysical()
    {
        return Memory::Read<Physical*>((uintptr_t)this + Offsets::Player::Physical);
    }

    PlayerBody* GetPlayerBody()
    {
        return Memory::Read<PlayerBody*>((uintptr_t)this + Offsets::Player::playerBody);
    }

    PlayerBones* GetPlayerBones()
    {
        return Memory::Read<PlayerBones*>((uintptr_t)this + Offsets::Player::PlayerBones); //<PlayerBones>k__BackingField
    }

    PlayerProfile* GetPlayerProfile()
    {
        return Memory::Read<PlayerProfile*>((uintptr_t)this + Offsets::Player::Profile); //<Profile>k__BackingField
    }

    //HealthController* GetHealthController()
    //{
    //    return Memory::Read<HealthController*>((uintptr_t)this + Offsets::Player::HealthController); //_healthController
    //}

    CharacterController* GetCharacterController()
    {
        return Memory::Read<CharacterController*>((uintptr_t)this + Offsets::Player::CharacterController); //_characterController
    }

    MovementContext* GetMovementContext()
    {
        return Memory::Read<MovementContext*>((uintptr_t)this + Offsets::Player::MovementContext); //<MovementContext>k__BackingField
    }

    ProceduralWeaponAnimation* GetProceduralWeaponAnimation()
    {
        return Memory::Read<ProceduralWeaponAnimation*>((uintptr_t)this + Offsets::Player::ProceduralWeaponAnimation);
    }

    HandsController* GetHandsController()
    {
        return Memory::Read<HandsController*>((uintptr_t)this + Offsets::Player::HandsController); //_handsController
    }

    Vector3 GetPosition()
    {
        Vector3 result = Vector3();
        this->GetPlayerBones()->BodyTransform()->Original()->Position(&result);
        return result;
    }

    bool IsScav();
    bool IsBot();

    Vector3 GetHumanBonePosition3D(HumanBoneType type);
    Vector3 GetHumanBonePosition(HumanBoneType type);

    Transform* GetBoneTransform(int32_t index);

    Transform* GetHumanBoneTransform(HumanBoneType type);
    Transform* GetFireportTransform(PlayerBoneType type);

    Vector3 GetBonePosition3D(PlayerBoneType type);
    Vector3 GetBonePosition(PlayerBoneType type);

    Vector3 GetCameraPosition();

    Vector3 GetHeadPosition();
    Vector3 GetScreenPosition();

    bool IsOnScreen();
    float GetDistance();
    float GetLocalDistance(Vector3 TargetPos);
};