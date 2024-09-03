#include "Logger.hpp"
#include <cstdio>

void* CLogger::hstdout = nullptr;

bool CLogger::Init()
{
	if (::AllocConsole() == 0)
		return false;
	
	if (!((hstdout = GetStdHandle(STD_OUTPUT_HANDLE))))
		return false;

	if (SetConsoleTitleA("Escape From Senko Hug") == FALSE)
		Log("Failed to set console name");

	return true;
}

void CLogger::Log(std::string format, ...)
{
	format.append("\n");
	va_list list;
	va_start(list, format);
	char buffer[256];
	(void)vsnprintf(buffer, sizeof(buffer), format.data(), list);
	WriteConsoleA(hstdout, buffer, strlen(buffer), NULL, NULL);
	va_end(list);
}

void CLogger::Log(std::wstring format, ...)
{
	format.append(L"\n");
	va_list list;
	va_start(list, format);
	wchar_t buffer[256];
	(void)vswprintf(buffer, sizeof(buffer), format.data(), list);
	WriteConsoleW(hstdout, buffer, wcslen(buffer), NULL, NULL);
	va_end(list);
}

