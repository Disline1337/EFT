#pragma once
#include <cstdint>
#include <memory>

class VMTHook
{
	uintptr_t** ppTable = nullptr;
	size_t functionCount = 0;

	std::unique_ptr<uintptr_t[]> hookedTable = nullptr;
	uintptr_t* originalTable = nullptr;
	void* vmt_memcpy(void* destination, const void* source, std::size_t size);
public:
	VMTHook();
	~VMTHook();

	bool Initialize(void* ppTable);
	bool CreateHook(void* pDetour, const size_t vIndex);
	bool DisableHook(const size_t vIndex);

	template <typename T = void*> inline const T GetFunctionPtr(size_t vIndex)
	{
		return reinterpret_cast<T>(this->originalTable[vIndex]);
	}
};
