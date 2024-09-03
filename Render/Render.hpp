#pragma once
#include <memory>
#include <D3D11.h>
#include <d3d9.h>
#include <D2D1.h>
#include <unordered_map>
#include <dwrite_1.h>
#include <string>
#include <string_view>

#include <Global.h>
#include <SDK/Color4.h>
#include <SDK/Vector.h>

constexpr auto M_PI = 3.14159265358979323846f;


#define RET_CHK(x) if ( x != S_OK ) return

class CRender {
public:
	static ID2D1Factory* m_pInterface;
	static ID2D1RenderTarget* m_pCanvas;
	static IDWriteFactory1* m_pTextEngine;
	static IDWriteTextFormat* m_pTextFormat;
	static ID2D1SolidColorBrush* m_pSolidBrush;
	static bool initialized;

	static bool Init(IDXGISwapChain* SwapChain);

	static bool new_frame(IDXGISwapChain* SwapChain);
	static void end_frame();
	static void reset_canvas();
	static void rectangle_filled(Vector2 pos, Vector2 size, const Color4 color);
	static void rectangle(Vector2 pos, Vector2 size, const Color4 color, float thickness = 1.2f);
	static void rectangle_filled(Square2 rec, const Color4 color);
	static void rectangle(Square2 rec, const Color4 color, float thickness = 1.2f);
	static void line(const Vector2 start, const Vector2 end, Color4 color, bool outl = false, float thickness = 1.f);
	static void circle(const Vector2 start, Color4 color, float radius, float thickness);
	static Vector2 get_text_size(std::wstring text, float sz);
	static void gradient_rect(Vector2 pos, Vector2 size, const Color4 color, const Color4 color_2, bool horizontal);
	static void filled_circle(const Vector2 start, Color4 color, float radius);

	template <typename ...Args>
	static void text(const Vector2 pos, const Color4 clr, const float sz, bool center, bool outline, const std::wstring_view text, Args&&... args) {
		const auto size = static_cast<std::size_t>(std::swprintf(nullptr, 0, text.data(), std::forward<Args>(args)...) + 1);

		const std::unique_ptr<wchar_t[]> buffer(new wchar_t[size]);
		std::swprintf(buffer.get(), size, text.data(), std::forward<Args>(args)...);

		const auto str = std::wstring(buffer.get(), buffer.get() + size - 1);
		const auto str_len = static_cast<std::uint32_t>(str.size());

		IDWriteTextLayout* dwrite_layout = nullptr;
		RET_CHK(m_pTextEngine->CreateTextLayout(str.c_str(), str_len, m_pTextFormat, Global::screen_size.x, Global::screen_size.y, &dwrite_layout));

		const DWRITE_TEXT_RANGE range
		{
			0,
			str_len
		};

		dwrite_layout->SetFontSize(sz, range);

		if (center) {
			m_pSolidBrush->SetColor(D2D1::ColorF(D2D1::ColorF::Black));
			DWRITE_TEXT_METRICS TextInfo;
			dwrite_layout->GetMetrics(&TextInfo);
			Vector2 TextSize = { TextInfo.width / 2.f, TextInfo.height / 2.f };
			const auto x = pos.x - TextSize.x;
			const auto y = pos.y - TextSize.y;
			if (outline) {

				m_pCanvas->DrawTextLayout(D2D1::Point2F(x - 1, y), dwrite_layout, m_pSolidBrush);
				m_pCanvas->DrawTextLayout(D2D1::Point2F(x + 1, y), dwrite_layout, m_pSolidBrush);
				m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y - 1), dwrite_layout, m_pSolidBrush);
				m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y + 1), dwrite_layout, m_pSolidBrush);
			}

			m_pSolidBrush->SetColor(D2D1::ColorF(clr.r / 255.f, clr.g / 255.f, clr.b / 255.f, clr.a / 255.f));

			m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y), dwrite_layout, m_pSolidBrush);
			dwrite_layout->Release();
			return;
		}


		m_pSolidBrush->SetColor(D2D1::ColorF(D2D1::ColorF::Black));

		if (outline) {
			const auto x = pos.x;
			const auto y = pos.y;

			m_pCanvas->DrawTextLayout(D2D1::Point2F(x - 1, y), dwrite_layout, m_pSolidBrush);
			m_pCanvas->DrawTextLayout(D2D1::Point2F(x + 1, y), dwrite_layout, m_pSolidBrush);
			m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y - 1), dwrite_layout, m_pSolidBrush);
			m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y + 1), dwrite_layout, m_pSolidBrush);
		}

		m_pSolidBrush->SetColor(D2D1::ColorF(clr.r / 255.f, clr.g / 255.f, clr.b / 255.f, clr.a / 255.f));
		m_pCanvas->DrawTextLayout(D2D1::Point2F(pos.x, pos.y), dwrite_layout, m_pSolidBrush);
		dwrite_layout->Release();
	}
	template <typename ...Args>
	static void boldtext(const Vector2 pos, const Color4 clr, const float sz, bool center, bool outline, const std::wstring_view text, Args&&... args) {
		const auto size = static_cast<std::size_t>(std::swprintf(nullptr, 0, text.data(), std::forward<Args>(args)...) + 1);

		const std::unique_ptr<wchar_t[]> buffer(new wchar_t[size]);
		std::swprintf(buffer.get(), size, text.data(), std::forward<Args>(args)...);

		const auto str = std::wstring(buffer.get(), buffer.get() + size - 1);
		const auto str_len = static_cast<std::uint32_t>(str.size());

		IDWriteTextLayout* dwrite_layout = nullptr;
		RET_CHK(m_pTextEngine->CreateTextLayout(str.c_str(), str_len, m_pTextFormat, Global::screen_size.x, Global::screen_size.y, &dwrite_layout));

		const DWRITE_TEXT_RANGE range
		{
			0,
			str_len
		};

		dwrite_layout->SetFontSize(sz, range);
		dwrite_layout->SetFontWeight(DWRITE_FONT_WEIGHT_EXTRA_BOLD, range);

		if (center) {
			m_pSolidBrush->SetColor(D2D1::ColorF(D2D1::ColorF::Black));
			DWRITE_TEXT_METRICS TextInfo;
			dwrite_layout->GetMetrics(&TextInfo);
			Vector2 TextSize = { TextInfo.width / 2.f, TextInfo.height / 2.f };
			const auto x = pos.x - TextSize.x;
			const auto y = pos.y - TextSize.y;
			if (outline) {

				m_pCanvas->DrawTextLayout(D2D1::Point2F(x - 1, y), dwrite_layout, m_pSolidBrush);
				m_pCanvas->DrawTextLayout(D2D1::Point2F(x + 1, y), dwrite_layout, m_pSolidBrush);
				m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y - 1), dwrite_layout, m_pSolidBrush);
				m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y + 1), dwrite_layout, m_pSolidBrush);
			}

			m_pSolidBrush->SetColor(D2D1::ColorF(clr.r / 255.f, clr.g / 255.f, clr.b / 255.f, clr.a / 255.f));

			m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y), dwrite_layout, m_pSolidBrush);
			dwrite_layout->Release();
			return;
		}


		m_pSolidBrush->SetColor(D2D1::ColorF(D2D1::ColorF::Black));

		if (outline) {
			const auto x = pos.x;
			const auto y = pos.y;

			m_pCanvas->DrawTextLayout(D2D1::Point2F(x - 1, y), dwrite_layout, m_pSolidBrush);
			m_pCanvas->DrawTextLayout(D2D1::Point2F(x + 1, y), dwrite_layout, m_pSolidBrush);
			m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y - 1), dwrite_layout, m_pSolidBrush);
			m_pCanvas->DrawTextLayout(D2D1::Point2F(x, y + 1), dwrite_layout, m_pSolidBrush);
		}

		m_pSolidBrush->SetColor(D2D1::ColorF(clr.r / 255.f, clr.g / 255.f, clr.b / 255.f, clr.a / 255.f));
		m_pCanvas->DrawTextLayout(D2D1::Point2F(pos.x, pos.y), dwrite_layout, m_pSolidBrush);
		dwrite_layout->Release();
	}
};