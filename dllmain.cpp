#include <windows.h>

#include "Domain/Domain.hpp"
#include "Hooks/Hooks.hpp"
#include "Logger/Logger.hpp"
#include "SDK/Unity.hpp"

bool start()
{
#ifdef _DEBUG
	if (!CLogger::Init()) return false;
#endif
	if (!Unity::Init()) return false;
	if (!CDomain::Attach()) return false;

	CDomain::Dump();

	CHooks::Setup(Unity::GetD3D11SwapChain()->GetSwapChain());

	return true;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved)
{
	switch (reason)
	{
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(instance);
		if (!start())
			return FALSE;
		break;
	}
	return TRUE;
}