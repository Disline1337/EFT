#pragma once
#include <d3d11.h>

#include "SDK/Vector.h"

namespace Global
{
	namespace Render
	{
		inline UINT numViewports = 1;
		inline D3D11_VIEWPORT ViewPort;
		inline ID3D11Device* Device = nullptr;
		inline IDXGISwapChain* SwapChain = nullptr;
		inline ID3D11DeviceContext* ImmediateContext = nullptr;
		inline ID3D11RenderTargetView* RenderTargetView = nullptr;
	}

	namespace Unity
	{
		inline HWND window;
		inline WNDPROC wndproc;
	}

	inline Vector2 screen_size;
	inline Vector2 screen_center;
}
