#include "Utils.hpp"

#include <cstdint>
#include "Logger/Logger.hpp"
#include <winternl.h>
#include <sstream>

namespace ntspace
{
	typedef struct _LDR_DATA_TABLE_ENTRY_CUSTOM
	{
		PVOID Reserved1[2];
		LIST_ENTRY InMemoryOrderLinks;
		PVOID Reserved2[2];
		PVOID DllBase;
		PVOID Reserved3[1];
		ULONG64 SizeOfImage;
		UNICODE_STRING FullDllName;
		UNICODE_STRING BaseDllName;
		PVOID Reserved5[2];
#pragma warning(push)
#pragma warning(disable: 4201)
		union {
			ULONG CheckSum;
			PVOID Reserved6;
		} DUMMYUNIONNAME;
#pragma warning(pop)
		ULONG TimeDateStamp;
	} LDR_DATA_TABLE_ENTRY_CUSTOM, * PLDR_DATA_TABLE_ENTRY_CUSTOM;
}

uint64_t CUtils::GetModuleBase(const wchar_t* ModuleName)
{
	PPEB_LDR_DATA pLdrData = ((PTEB)__readgsqword(FIELD_OFFSET(NT_TIB, Self)))->ProcessEnvironmentBlock->Ldr;

	for (PLIST_ENTRY pEntry = pLdrData->InMemoryOrderModuleList.Flink; pEntry != &pLdrData->InMemoryOrderModuleList; pEntry = pEntry->Flink)
	{
		ntspace::LDR_DATA_TABLE_ENTRY_CUSTOM* pLdrEntry = CONTAINING_RECORD(pEntry, ntspace::LDR_DATA_TABLE_ENTRY_CUSTOM, InMemoryOrderLinks);

		if (!ModuleName)
			return (uint64_t)pLdrEntry[0].DllBase;

		if (wcscmp(ModuleName, pLdrEntry->BaseDllName.Buffer) == 0)
			return (uint64_t)pLdrEntry->DllBase;
	}

	return uint64_t();
}

// rework this for UD on BE daisy build
uint64_t CUtils::GetModuleBase(const char* ModuleName)
{
	std::wstringstream ss;
	ss << ModuleName;
	return GetModuleBase(ss.str().c_str());
}

uint64_t CUtils::GetModuleBase()
{
	PPEB_LDR_DATA pLdrData = ((PTEB)__readgsqword(FIELD_OFFSET(NT_TIB, Self)))->ProcessEnvironmentBlock->Ldr;

	PLIST_ENTRY pEntry = pLdrData->InMemoryOrderModuleList.Flink;
	ntspace::LDR_DATA_TABLE_ENTRY_CUSTOM* pLdrEntry = CONTAINING_RECORD(pEntry, ntspace::LDR_DATA_TABLE_ENTRY_CUSTOM, InMemoryOrderLinks);

	return (uint64_t)pLdrEntry[0].DllBase;
}

uint32_t CUtils::GetModuleSize(const wchar_t* ModuleName)
{
	PPEB_LDR_DATA pLdrData = ((PTEB)__readgsqword(FIELD_OFFSET(NT_TIB, Self)))->ProcessEnvironmentBlock->Ldr;

	for (PLIST_ENTRY pEntry = pLdrData->InMemoryOrderModuleList.Flink; pEntry != &pLdrData->InMemoryOrderModuleList; pEntry = pEntry->Flink)
	{
		ntspace::LDR_DATA_TABLE_ENTRY_CUSTOM* pLdrEntry = CONTAINING_RECORD(pEntry, ntspace::LDR_DATA_TABLE_ENTRY_CUSTOM, InMemoryOrderLinks);

		if (!ModuleName)
			return (uint32_t)pLdrEntry[0].SizeOfImage;

		if (wcscmp(ModuleName, pLdrEntry->BaseDllName.Buffer) == 0)
			return (uint32_t)pLdrEntry->SizeOfImage;
	}

	return uint32_t();
}

BYTE* CUtils::GetFuncAddress(HMODULE hModule, const char* szFunc)
{
	if (!hModule)
		return nullptr;

	BYTE* pBase = reinterpret_cast<BYTE*>(hModule);

	auto* pNT = reinterpret_cast<IMAGE_NT_HEADERS*>(pBase + reinterpret_cast<IMAGE_DOS_HEADER*>(pBase)->e_lfanew);
	auto* pExportDir = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(pBase + pNT->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);

	ULONG max = pExportDir->NumberOfNames;

	for (ULONG i = 0; i < max; ++i)
	{
		ULONG CurrNameRVA = reinterpret_cast<ULONG*>(pBase + pExportDir->AddressOfNames)[i];
		char* szName = reinterpret_cast<char*>(pBase + CurrNameRVA);

		if (strcmp(szName, szFunc) == 0)
		{
			USHORT Ordinal = reinterpret_cast<USHORT*>(pBase + pExportDir->AddressOfNameOrdinals)[i];
			ULONG RVA = reinterpret_cast<ULONG*>(pBase + pExportDir->AddressOfFunctions)[Ordinal];

			return pBase + RVA;
		}
	}

	return nullptr;
}

BYTE* CUtils::PatternScan(LPCSTR Pattern)
{
#define InRange(x, a, b) (x >= a && x <= b) 
#define GetBits(x) (InRange(x, '0', '9') ? (x - '0') : ((x - 'A') + 0xA))
#define GetByte(x) ((BYTE)(GetBits(x[0]) << 4 | GetBits(x[1])))

	auto ModuleStart = (PBYTE)GetModuleBase();

	if (!ModuleStart)
		return nullptr;

	auto pNtHeader = ((PIMAGE_NT_HEADERS)(ModuleStart + ((PIMAGE_DOS_HEADER)ModuleStart)->e_lfanew));
	auto ModuleEnd = (PBYTE)(ModuleStart + pNtHeader->OptionalHeader.SizeOfImage - 0x1000);

	ModuleStart += 0x1000;

	PBYTE FirstMatch = nullptr;
	const char* CurPatt = Pattern;

	for (; ModuleStart < ModuleEnd; ++ModuleStart)
	{
		bool SkipByte = (*CurPatt == '\?');

		if (SkipByte || *ModuleStart == GetByte(CurPatt))
		{
			if (!FirstMatch)
				FirstMatch = ModuleStart;

			SkipByte ? CurPatt += 2 : CurPatt += 3;

			if (CurPatt[-1] == 0)
				return FirstMatch;
		}
		else if (FirstMatch)
		{
			ModuleStart = FirstMatch;
			FirstMatch = nullptr;
			CurPatt = Pattern;
		}
	}

	return nullptr;
#undef InRange
#undef GetBits
#undef GetByte
}

BYTE* CUtils::PatternScanInModule(uint64_t ModuleBase, LPCSTR Pattern)
{
#define InRange(x, a, b) (x >= a && x <= b) 
#define GetBits(x) (InRange(x, '0', '9') ? (x - '0') : ((x - 'A') + 0xA))
#define GetByte(x) ((BYTE)(GetBits(x[0]) << 4 | GetBits(x[1])))

	auto ModuleStart = (PBYTE)ModuleBase;

	if (!ModuleStart)
		return nullptr;

	auto pNtHeader = ((PIMAGE_NT_HEADERS)(ModuleStart + ((PIMAGE_DOS_HEADER)ModuleStart)->e_lfanew));
	auto ModuleEnd = (PBYTE)(ModuleStart + pNtHeader->OptionalHeader.SizeOfImage - 0x1000);

	ModuleStart += 0x1000;

	PBYTE FirstMatch = nullptr;
	const char* CurPatt = Pattern;

	for (; ModuleStart < ModuleEnd; ++ModuleStart)
	{
		bool SkipByte = (*CurPatt == '\?');

		if (SkipByte || *ModuleStart == GetByte(CurPatt))
		{
			if (!FirstMatch)
				FirstMatch = ModuleStart;

			SkipByte ? CurPatt += 2 : CurPatt += 3;

			if (CurPatt[-1] == 0)
			{
				CLogger::Log("[%s] founded %p", __FUNCTION__, FirstMatch);
				return FirstMatch;
			}
		}
		else if (FirstMatch)
		{
			ModuleStart = FirstMatch;
			FirstMatch = nullptr;
			CurPatt = Pattern;
		}
	}
	CLogger::Log("[%s] Not Found\n%s", __FUNCTION__, Pattern);
	return nullptr;
#undef InRange
#undef GetBits
#undef GetByte
}