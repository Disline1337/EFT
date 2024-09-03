#pragma once
#include <windows.h>
#include <string>
class CLogger
{
	static void* hstdout;
public:
	static bool Init();
	static void Log(std::string format, ...);
	static void Log(std::wstring format, ...);
};