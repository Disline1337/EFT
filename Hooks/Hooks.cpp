#include "Hooks.hpp"

#include <Global.h>
#include <Render/Render.hpp>

#include "Core/Core.hpp"
#include "engine/vmthook.h"
#include "Features/Features.hpp"
#include "Menu/ui.hpp"
#include "Menu/fgui/FInput.hpp"
#include "Menu/fgui/FRenderer.hpp"

CHooks::tPresentScene CHooks::present_original = nullptr;
CHooks::tResizeBuffers CHooks::resize_original = nullptr;

void CHooks::Setup(IDXGISwapChain* swapChain)
{
	auto present = new VMTHook();
	present->Initialize(swapChain);
	present->CreateHook(reinterpret_cast<PVOID>(present_hook), 8);
	present_original = present->GetFunctionPtr<tPresentScene>(8);


	auto resize = new VMTHook();
	resize->Initialize(swapChain);
	resize->CreateHook(reinterpret_cast<PVOID>(resize_hook), 13);
	resize_original = resize->GetFunctionPtr<tResizeBuffers>(13);
}

using namespace Global::Render;

HRESULT CHooks::present_hook(IDXGISwapChain* swapChain, UINT syncInterval, UINT flags) {
	static Vector2 text_size = { 0, 0 };
	if (!Device) {
		swapChain->GetDevice(__uuidof(Device), reinterpret_cast<PVOID*>(&Device));
		Device->GetImmediateContext(&ImmediateContext);

		ID3D11Texture2D* renderTarget = nullptr;
		swapChain->GetBuffer(0, __uuidof(renderTarget), reinterpret_cast<PVOID*>(&renderTarget));
		Device->CreateRenderTargetView(renderTarget, nullptr, &RenderTargetView);
		renderTarget->Release();

		CRender::Init(swapChain);
		FGUI_INPUT_WIN32::OnEntryPoint();
		FGUI_D3D11::OnEntryPoint();

	}
	ImmediateContext->OMSetRenderTargets(1, &RenderTargetView, nullptr);
	ImmediateContext->RSGetViewports(&numViewports, &ViewPort);
	Global::screen_size = { ViewPort.Width, ViewPort.Height };
	Global::screen_center = { ViewPort.Width / 2.0f, ViewPort.Height / 2.0f };

	//if (GetAsyncKeyState(VK_INSERT) & 1)
	//	settings::menu = !settings::menu;

	if (CRender::new_frame(swapChain)) {
		if (!plusminus::ui::init)
			plusminus::ui::OnSetupDevice();

		plusminus::ui::vars::Container->Render();

		CFeatures::loop();

		if (plusminus::ui::get_bool(("draw fov")))
			CRender::circle(Global::screen_center, plusminus::ui::get_color(("draw fov")), plusminus::ui::get_float(("aimbot fov")), 1.f);

		CRender::end_frame();
	}

	return present_original(swapChain, syncInterval, flags);
}

HRESULT CHooks::resize_hook(IDXGISwapChain* swapChain, UINT bufferCount, UINT width, UINT height, DXGI_FORMAT newFormat, UINT swapChainFlags) {
	CRender::reset_canvas();

	if (RenderTargetView)
		RenderTargetView->Release();

	if (ImmediateContext)
		ImmediateContext->Release();

	if (Device)
		Device->Release();

	Device = nullptr;

	return resize_original(swapChain, bufferCount, width, height, newFormat, swapChainFlags);
}
