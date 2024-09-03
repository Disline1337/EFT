#pragma once
#include <d3d11.h>

class CHooks
{
	typedef HRESULT(__fastcall* tPresentScene)(IDXGISwapChain* swapChain, UINT syncInterval, UINT flags);
	typedef HRESULT(__fastcall* tResizeBuffers)(IDXGISwapChain* swapChain, UINT bufferCount, UINT width, UINT height, DXGI_FORMAT newFormat, UINT swapChainFlags);
	static tPresentScene present_original;
	static tResizeBuffers resize_original;
public:
	static void Setup(IDXGISwapChain* swapChain);
	static HRESULT present_hook(IDXGISwapChain* swapChain, UINT SyncInterval, UINT Flags);
	static HRESULT resize_hook(IDXGISwapChain* swapChain, UINT bufferCount, UINT width, UINT height, DXGI_FORMAT newFormat, UINT swapChainFlags);
};
