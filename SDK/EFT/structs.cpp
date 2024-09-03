#include "structs.hpp"

#include "Core/Core.hpp"
#include "Logger/Logger.hpp"
#include "Render/Render.hpp"
#include "SDK/Matrix4x4.h"

enum MonoOrStereoscopicEye : int32_t
{
	Left,
	Right,
	Mono
};

typedef PVOID(__fastcall* tGetPositionInjected)(Transform* instance, Vector3* OutPos);
tGetPositionInjected GetPositionInjected = nullptr;

typedef PVOID(__fastcall* tGetRotationInjected)(Transform* instance, Vector3* OutPos);
tGetRotationInjected GetRotationInjected = nullptr;

typedef Transform* (__fastcall* tGetComponentTransformInjected)(Component* instance);
tGetComponentTransformInjected GetComponentTransformInjected = nullptr;

typedef PVOID(__fastcall* tWorldToScreenPointInjected)(Camera* instance, Vector3* WorldPos, MonoOrStereoscopicEye eye, Vector3* ScreenPos);
tWorldToScreenPointInjected WorldToScreenPointInjected = nullptr;

void Transform::Position(Vector3* vec)
{
	uintptr_t procedure = Unity::UnityPlayer + Offsets::Transform::get_position_Inj;

	if (!procedure)
		return;

	GetPositionInjected = reinterpret_cast<tGetPositionInjected>(procedure);

	GetPositionInjected(this, vec);
}

void Transform::Rotation(Vector3* vec)
{
	uintptr_t procedure = Unity::UnityPlayer + Offsets::Transform::get_rotation_Inj;
	if (!procedure)
		return;
	GetRotationInjected = reinterpret_cast<tGetRotationInjected>(procedure);
	GetRotationInjected(this, vec);
}


Transform* Component::GetComponentTransform()
{
	//?Component_Get_Custom_PropTransform
	uintptr_t procedure = Unity::UnityPlayer + Offsets::Component::get_transform;

	if (!procedure)
		return nullptr;

	GetComponentTransformInjected = reinterpret_cast<tGetComponentTransformInjected>(procedure);

	return GetComponentTransformInjected(this);
}
//float Camera::get_aspect_ratio() {
//	uintptr_t procedure = Unity::UnityPlayer + 0x92B5F0;
//	const static auto get_aspect_fn = reinterpret_cast<float(__fastcall*)(void*)>(procedure);//UnityEngine.Camera::get_aspect
//	return get_aspect_fn(this);
//}
//void Camera::set_aspect_ratio(float value) {
//	uintptr_t procedure = Unity::UnityPlayer + 0x92D660;
//	const static auto set_aspect_fn = reinterpret_cast<void(__fastcall*)(void*, float)>(procedure);//UnityEngine.Camera::set_aspect
//	return set_aspect_fn(this, value);
//}
Vector3 Camera::WorldToScreen(Vector3 WorldPos)
{
	if (!Core::m_FPSCamera)
		return { };

	Matrix4x4 temp_matrix;
	Memory::copy(Core::m_FPSCamera + 0xDC, &temp_matrix, sizeof(temp_matrix));

	auto CameraMatrix = temp_matrix;
	auto ViewMatrix = CameraMatrix.Transpose();

	Vector3 translation = { ViewMatrix[3][0], ViewMatrix[3][1], ViewMatrix[3][2] };
	Vector3 up = { ViewMatrix[1][0], ViewMatrix[1][1], ViewMatrix[1][2] };
	Vector3 right = { ViewMatrix[0][0], ViewMatrix[0][1], ViewMatrix[0][2] };

	auto w = translation.Dot(WorldPos) + ViewMatrix[3][3];

	if (w < 0.1f)
		return { };

	auto x = right.Dot(WorldPos) + ViewMatrix[0][3];
	auto y = up.Dot(WorldPos) + ViewMatrix[1][3];

	Vector3 ScreenPos = { };

	ScreenPos.x = (Unity::displayWidth / 2) * (1.f + x / w);
	ScreenPos.y = (Unity::displayHeight / 2) * (1.f - y / w);
	ScreenPos.z = 0.0f;

	return ScreenPos;
}
Vector3 Camera::WorldToScreenPoint(Vector3* WorldPos)
{
	Vector3 ScreenPos = Vector3();

	uintptr_t procedure = Unity::UnityPlayer + Offsets::Camera::WorldToScreenPoint_Injected;

	if (!procedure)
		return {};

	WorldToScreenPointInjected = (tWorldToScreenPointInjected)procedure;

	WorldToScreenPointInjected(this, WorldPos, Mono, &ScreenPos);

	if (ScreenPos.z < 0.098f)
		return {};

	return ScreenPos;
}

Transform* Player::GetBoneTransform(int32_t index)
{
	auto playerBody = this->GetPlayerBody();

	if (!playerBody)
		return nullptr;

	auto skeletonJoint = playerBody->GetSkeletonRootJoint();

	if (!skeletonJoint)
		return nullptr;


	//playerBody->GearChams();


//playerBody->GearChams();

/*if (!MemoryUtils::IsAddressValid(GearChams))
	return nullptr;*/


	auto boneListner = skeletonJoint->GetBoneListner();

	if (!boneListner)
		return nullptr;

	auto boneArray = boneListner->GetBoneArray();

	if (!boneArray)
		return nullptr;

	Transform* boneTransform = nullptr;

	if (index == 228)
		boneTransform = *reinterpret_cast<Transform**>(uintptr_t(boneArray) + Offsets::Player::CompositeDisposable);
	else
		boneTransform = *reinterpret_cast<Transform**>(uintptr_t(boneArray) + (0x20 + (index * 8)));

	//const auto boneTransform = *reinterpret_cast<Transform**>(uintptr_t(boneArray) + (0x20 + (index * 8)));

	if (!boneTransform)
		return nullptr;

	return boneTransform;
}

Transform* Player::GetHumanBoneTransform(HumanBoneType type)
{
	auto playerBody = this->GetPlayerBody();

	if (!playerBody)
		return nullptr;

	auto skeletonJoint = playerBody->GetSkeletonRootJoint();

	if (!skeletonJoint)
		return nullptr;

	List<Transform>* humanBones = skeletonJoint->Values();

	if (!humanBones)
		return nullptr;

	auto boneList = humanBones->listBase;
	int boneCount = humanBones->itemCount;

	if (boneCount <= 0 || !boneList)
		return nullptr;

	Transform* humanBone = boneList->entries[type];

	if (!humanBone)
		return nullptr;

	return humanBone;
}

bool Player::IsScav()
{
	auto profile = this->GetPlayerProfile();
	auto info = profile->m_PlayerInfo;

	return info->RegistrationDate > 0 && info->Side == 4;
}

bool Player::IsBot()
{
	auto profile = this->GetPlayerProfile();
	auto info = profile->m_PlayerInfo;

	return info->RegistrationDate <= 0;
}

Vector3 Player::GetHumanBonePosition3D(HumanBoneType type)
{
	Vector3 bonePos = Vector3();

	auto boneTransform = this->GetBoneTransform(type);

	if (!boneTransform)
		return bonePos;

	boneTransform->Position(&bonePos);

	return bonePos;
}

Vector3 Player::GetHumanBonePosition(HumanBoneType type)
{
	Vector3 bonePos = Vector3();

	auto boneTransform = this->GetBoneTransform(type);

	if (!boneTransform)
		return bonePos;

	boneTransform->Position(&bonePos);

	Vector3 bonePos2d = Core::m_Camera->WorldToScreen(bonePos);

	if (bonePos2d.Zero())
		return {};

	return bonePos2d;
}

Transform* Player::GetFireportTransform(PlayerBoneType type)
{
	return this->GetPlayerBones()->GetBoneByType(type)->Original();
}

Vector3 Player::GetBonePosition3D(PlayerBoneType type)
{
	Vector3 bonePos = Vector3();

	if (type == PlayerBoneType::Neck)
		this->GetPlayerBones()->Neck()->Position(&bonePos);
	else if (type == PlayerBoneType::Spine1)
		this->GetPlayerBones()->Spine1()->Position(&bonePos);
	else
		this->GetPlayerBones()->GetBoneByType(type)->Original()->Position(&bonePos);

	if (bonePos.Zero())
		return {};

	return bonePos;
}

Vector3 Player::GetBonePosition(PlayerBoneType type)
{
	Vector3 bonePos = Vector3();

	if (type == PlayerBoneType::Neck)
		this->GetPlayerBones()->Neck()->Position(&bonePos);
	else if (type == PlayerBoneType::Spine1)
		this->GetPlayerBones()->Spine1()->Position(&bonePos);
	else
		this->GetPlayerBones()->GetBoneByType(type)->Original()->Position(&bonePos);

	Vector3 bonePos2d = Core::m_Camera->WorldToScreen(bonePos);

	if (bonePos2d.Zero())
		return {};

	return bonePos2d;

	/*bonePos = EFTCore::m_Camera->WorldToScreenPoint(&bonePos);

	if (bonePos.Zero())
		return Vector3();

	bonePos.y = Unity::displayHeight - bonePos.y;

	return bonePos;*/
}

Vector3 Player::GetCameraPosition()
{
	Vector3 result = { };

	if (Core::m_Camera == nullptr)
		return result;

	Core::m_Camera->GetComponentTransform()->Position(&result);

	return result;
}

Vector3 Player::GetHeadPosition()
{
	Vector3 result = Vector3();

	this->GetPlayerBones()->Head()->Original()->Position(&result);

	result = Core::m_Camera->WorldToScreenPoint(&result);

	if (result.Zero())
		return {};

	result.y = Unity::displayHeight - result.y;

	return result;
}

Vector3 Player::GetScreenPosition()
{
	Vector3 result = Vector3();

	this->GetPlayerBones()->BodyTransform()->Original()->Position(&result);

	result = Core::m_Camera->WorldToScreenPoint(&result);

	if (result.Zero())
		return {};

	result.y = Unity::displayHeight - result.y;

	return result;
}

bool Player::IsOnScreen()
{
	if (!Core::m_Camera)
		return false;

	auto screenPoint = this->GetScreenPosition();

	return screenPoint.z > 0.01f && screenPoint.x > -5.f && screenPoint.y > -5.f && screenPoint.x < Unity::displayWidth && screenPoint.y < Unity::displayHeight;
}

float Player::GetDistance()
{
	if (Core::m_Camera == nullptr)
		return 0;

	Vector3 pos = this->GetPosition();
	Vector3 camera_pos = this->GetCameraPosition();

	return pos.Distance(camera_pos);
}

float Player::GetLocalDistance(Vector3 TargetPos)
{
	if (Core::m_Camera == nullptr)
		return 0;

	if (TargetPos.Zero())
		return 0;

	Vector3 pos = this->GetPosition();

	return TargetPos.Distance(pos);
}