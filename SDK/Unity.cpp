#include "Unity.hpp"

#include "Memory/Memory.hpp"
#include "Utils/Utils.hpp"

//#include "Utils/ModuleUtils.hpp"
//#include <Protect/xor.hpp>
//
//#include "CRT/CRT.hpp"

uint64_t Unity::UnityPlayer = 0;
uint64_t Unity::UnityGameWindow = 0;
uint64_t Unity::UnitySwapChainPtr = 0;
uint64_t Unity::UnityGameObjectManager = 0;

float Unity::displayWidth = 0.0f;
float Unity::displayHeight = 0.0f;

IDXGISwapChain* D3D11SwapChain::GetSwapChain() const
{
	return m_SwapChain;
}

BOOL Unity::Init()
{
	const auto str = L"UnityPlayer.dll";
	UnityPlayer = CUtils::GetModuleBase(str);

	if (!UnityPlayer)
	{
		return FALSE;
	}

	auto address = CUtils::PatternScanInModule(UnityPlayer, "48 8B 0D ? ? ? ? E8 ? ? ? ? 48 8B 03 48 8B CB 48 83 C4 20 5B");

	if (!address)
	{
		return FALSE;
	}

	auto SwapChainPtrVA = ToRVA(address, 7);

	UnitySwapChainPtr = reinterpret_cast<uint64_t>(SwapChainPtrVA);

	address = CUtils::PatternScanInModule(UnityPlayer, "48 8B 15 ? ? ? ? 48 83 C2 20 48 3B DA 74 36");

	if (!address)
	{
		return FALSE;
	}

	auto GameObjectManagerPtrVA = ToRVA(address, 7);

	UnityGameObjectManager = reinterpret_cast<uint64_t>(GameObjectManagerPtrVA);

	address = CUtils::PatternScanInModule(UnityPlayer, "48 8B 1D ? ? ? ? 48 8B F8 E8 ? ? ? ? 84 C0");

	if (!address)
	{
		return FALSE;
	}

	auto GameWindowPtrVA = ToRVA(address, 7);

	UnityGameWindow = reinterpret_cast<uint64_t>(GameWindowPtrVA);

	return TRUE;
}

D3D11SwapChain* Unity::GetD3D11SwapChain()
{
	return Memory::Read<D3D11SwapChain*>(Unity::UnitySwapChainPtr);
}

const char* GameObject::GetName()
{
	return Memory::Read<const char*>(reinterpret_cast<uintptr_t>(this) + 0x60);//Name : String
}