#pragma once
#include "Mono.hpp"

class CDomain
{
	static Mono_Domain* Root;
	static Mono_Assembly* AssembledCSharp;
	static Mono_Assembly* AssembledCoreModule;
	static Mono_Image* AssemblyCSharp;
	static Mono_Image* Core;
public:
	static bool Attach();
	static void Dump();
};