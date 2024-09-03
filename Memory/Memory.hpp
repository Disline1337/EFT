#pragma once
#include <codecvt>
#include <cstdint>
#include <vector>
#include <windows.h>

#define ToRVA(address, size) ((uint8_t*)((uint64_t)(address) + *(int32_t*)((uint64_t)(address) + ((size) - sizeof(int32_t))) + (size)))

constexpr uintptr_t MinimumUserAddress = 0x0000000000010000;
constexpr uintptr_t MaximumUserAddress = 0x00007FFFFFFFFFFF;

class Memory
{
	static bool IsValidPtr(uint64_t address)
	{
		return (address && sizeof(address)) ? true : false;
	}

	static std::uintptr_t ToAddress(const void* pointer)
	{
		return reinterpret_cast<std::uintptr_t>(pointer);
	}

	static bool IsUserAddress(std::uintptr_t address)
	{
		return (address >= MinimumUserAddress && address <= MaximumUserAddress);
	}

	static bool IsUserAddress(const void* pointer)
	{
		const auto address = ToAddress(pointer);
		return IsUserAddress(address);
	}

	auto valid_pointer(uintptr_t pointer) -> bool {
		return (pointer && pointer > 0xFFFFFF && pointer < 0x7FFFFFFFFFFF);
	}

public:
	static bool IsAddressValid(const void* pointer)
	{
		const auto address = ToAddress(pointer);
		return IsAddressValid(address);
	}

	static bool IsAddressValid(std::uintptr_t address)
	{
		return IsUserAddress(address);
	}

	template <typename Type> static Type Read(uint64_t const address)
	{
		if (IsAddressValid(address))
			return *reinterpret_cast<Type*>(address);

		return Type();
	}

	template <typename Type> static void Write(uint64_t const address, Type data)
	{
		if (!IsAddressValid(address))
			return;

		*reinterpret_cast<Type*>(address) = data;
	}

	template <typename Type>
	static Type ReadChain(uint64_t address, std::vector<uint64_t> chain)
	{
		uint64_t current = address;
		for (int i = 0; i < chain.size() - 1; i++)
		{
			current = Read<uint64_t>(current + chain[i]);
			if (!current)
				return Type();
		}
		return Read<Type>(current + chain[chain.size() - 1]);
	}

	static void* memutils_memcpy(void* destination, const void* source, std::size_t size)
	{
		auto data_source = static_cast<const std::uint8_t*>(source);
		auto data_destination = static_cast<std::uint8_t*>(destination);

		__movsb(data_destination, data_source, size);
		return data_destination;
	}

	static BOOL copy(uint64_t address, LPVOID lpBuffer, SIZE_T nSize)
	{
		return memutils_memcpy(lpBuffer, (LPVOID)address, nSize) != 0;
	}

	template<typename T>
	static T ReadCopy(uint64_t address)
	{
		T buffer{ };
		copy(address, &buffer, sizeof(T));
		return buffer;
	}

	static std::string GetUnicodeString(uint64_t address, int strLength)
	{
		char16_t wcharTmp[64] = { '\0' };
		copy(address, wcharTmp, strLength * 2);

		std::string utfStr = std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>{}.to_bytes(wcharTmp);

		return utfStr;
	}
};


