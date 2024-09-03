#include "Render.hpp"

ID2D1Factory* CRender::m_pInterface = nullptr;
ID2D1RenderTarget* CRender::m_pCanvas = nullptr;
IDWriteFactory1* CRender::m_pTextEngine = nullptr;
IDWriteTextFormat* CRender::m_pTextFormat = nullptr;
ID2D1SolidColorBrush* CRender::m_pSolidBrush = nullptr;
bool CRender::initialized = false;

bool CRender::Init(IDXGISwapChain* SwapChain) {
	if (!initialized) {
		initialized = true;
		D2D1_FACTORY_OPTIONS CreateOpt = { D2D1_DEBUG_LEVEL_NONE };
		DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(m_pTextEngine), (IUnknown**)&m_pTextEngine);
		D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), &CreateOpt, (void**)&m_pInterface);
		m_pTextEngine->CreateTextFormat((L"Tahoma"), NULL, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 10.f, L"", &m_pTextFormat);
		if (!m_pInterface || !m_pTextEngine || !m_pTextFormat) return false;
	}

	ID3D11Device* d3d_device;
	if (SwapChain->GetDevice(IID_PPV_ARGS(&d3d_device)))
		return false;

	WORD flagsOffset = *(WORD*)((*(uintptr_t**)d3d_device)[38] + 2);
	int& flags = *(INT*)((uintptr_t)d3d_device + flagsOffset);
	d3d_device->Release();

	IDXGISurface* d3d_bbuf;
	if (SwapChain->GetBuffer(0, IID_PPV_ARGS(&d3d_bbuf)))
		return false;

	D2D1_RENDER_TARGET_PROPERTIES d2d_prop = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_HARDWARE, D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED));

	// set flags just for target creating,
	flags |= 0x20;
	HRESULT canvas_state = m_pInterface->CreateDxgiSurfaceRenderTarget(d3d_bbuf, d2d_prop, &m_pCanvas);
	flags &= ~0x20;

	d3d_bbuf->Release();

	if (canvas_state)
		return false;

	if (!m_pSolidBrush)
		m_pCanvas->CreateSolidColorBrush({}, &m_pSolidBrush);

	return true;
}

bool CRender::new_frame(IDXGISwapChain* SwapChain) {
	if (!m_pCanvas && !Init(SwapChain))
		return false;

	m_pCanvas->BeginDraw();
	return true;
}

void  CRender::end_frame() {
	HRESULT state = m_pCanvas->EndDraw();
	if (state == D2DERR_RECREATE_TARGET)
		reset_canvas();
}

void CRender::reset_canvas() {
	if (m_pCanvas) {
		m_pCanvas->Release();
		m_pCanvas = nullptr;
	}
}

void CRender::rectangle_filled(Vector2 pos, Vector2 size, const Color4 color) {
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->FillRectangle(D2D1::RectF(pos.x, pos.y, pos.x + size.x, pos.y + size.y), m_pSolidBrush);
}

void CRender::rectangle(Vector2 pos, Vector2 size, const Color4 color, float thickness) {
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->DrawRectangle(D2D1::RectF(pos.x, pos.y, pos.x + size.x, pos.y + size.y), m_pSolidBrush, thickness, nullptr);
}

void CRender::rectangle_filled(Square2 rec, const Color4 color) {
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->FillRectangle(D2D1::RectF(rec.pos.x, rec.pos.y, rec.pos.x + rec.size.x, rec.pos.y + rec.size.y), m_pSolidBrush);
}

void CRender::rectangle(Square2 rec, const Color4 color, float thickness) {
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->DrawRectangle(D2D1::RectF(rec.pos.x, rec.pos.y, rec.pos.x + rec.size.x, rec.pos.y + rec.size.y), m_pSolidBrush, thickness, nullptr);
}

void CRender::line(const Vector2 start, const Vector2 end, Color4 color, bool outl, float thickness) {
	if (outl) {
		m_pSolidBrush->SetColor(D2D1::ColorF(D3DCOLOR_RGBA(0, 0, 0, 255), 1.f));
		m_pCanvas->DrawLine({ start.x, start.y }, { end.x, end.y }, m_pSolidBrush, thickness * 2);
	}
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->DrawLine({ start.x, start.y }, { end.x, end.y }, m_pSolidBrush, thickness);
}

void CRender::circle(const Vector2 start, Color4 color, float radius, float thickness) {
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->DrawEllipse({ { start.x, start.y }, radius, radius }, m_pSolidBrush, thickness);
}

Vector2 CRender::get_text_size(std::wstring text, float sz) {
	const auto& str = text;
	const auto str_len = static_cast<std::uint32_t>(str.length());

	IDWriteTextLayout* dwrite_layout = nullptr;
	RET_CHK(m_pTextEngine->CreateTextLayout(str.c_str(), str_len, m_pTextFormat, Global::screen_size.x, Global::screen_size.y, &dwrite_layout)) Vector2(0, 0);

	const DWRITE_TEXT_RANGE range
	{
		0,
		str_len
	};

	dwrite_layout->SetFontSize(sz, range);

	DWRITE_TEXT_METRICS metrics;
	dwrite_layout->GetMetrics(&metrics);

	return { metrics.width, metrics.height };
}


void CRender::gradient_rect(Vector2 pos, Vector2 size, const Color4 color, const Color4 color_2, bool horizontal) {
	D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES linearGradientBrushProperties = {};
	ID2D1GradientStopCollection* pGradientStops = NULL;
	ID2D1LinearGradientBrush* m_pLinearGradientBrush;

	D2D1_GRADIENT_STOP gradientStops[2]{};
	gradientStops[0].color = D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f);
	gradientStops[0].position = 0.0f;
	gradientStops[1].color = D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f);
	gradientStops[1].position = 1.0f;

	RET_CHK(m_pCanvas->CreateGradientStopCollection(
		gradientStops,
		2,
		D2D1_GAMMA_2_2,
		D2D1_EXTEND_MODE_CLAMP,
		&pGradientStops
	));

	RET_CHK(m_pCanvas->CreateLinearGradientBrush(
		D2D1::LinearGradientBrushProperties(
			D2D1::Point2F(pos.x, pos.y),
			D2D1::Point2F(pos.x + size.x, horizontal ? pos.y : pos.y + size.y)
		),
		pGradientStops,
		&m_pLinearGradientBrush
	));

	m_pCanvas->FillRectangle(D2D1::RectF(pos.x, pos.y, pos.x + size.x, pos.y + size.y), m_pLinearGradientBrush);
	m_pCanvas->DrawRectangle(D2D1::RectF(pos.x, pos.y, pos.x + size.x, pos.y + size.y), m_pLinearGradientBrush, 1, 0);
}

void CRender::filled_circle(const Vector2 start, Color4 color, float radius) {
	m_pSolidBrush->SetColor(D2D1::ColorF(color.r / 255.f, color.g / 255.f, color.b / 255.f, color.a / 255.f));
	m_pCanvas->FillEllipse({ { start.x, start.y}, radius,radius }, m_pSolidBrush);
}