#include "Renderer.h"
#define WIN32_CLEAN_AND_MEAN
#include <windows.h>

namespace Ares {
	static HDC s_BackBufferDC;
	static HBITMAP s_BackBufferBitmap;
	static HWND s_WindowHandle;


	void Renderer::Init(HWND hWnd) {
		s_WindowHandle = hWnd;
		HDC hdc = GetDC(hWnd);
		s_BackBufferDC = CreateCompatibleDC(hdc);

		RECT rect;
		GetClientRect(hWnd, &rect);
		s_BackBufferBitmap = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
		SelectObject(s_BackBufferDC, s_BackBufferBitmap);

		ReleaseDC(hWnd, hdc);
	}

	void Renderer::Clear(float r, float g, float b) {
		// Convert 0.0-1.0 float to 0-255 integer for Windows
		COLORREF color = RGB((int)(r * 255), (int)(g * 255), (int)(b * 255));

		// Get the handle to the active window's device context
		HWND hWnd = GetActiveWindow();
		HDC hdc = GetDC(hWnd);

		RECT rect;
		GetClientRect(hWnd, &rect);

		HBRUSH brush = CreateSolidBrush(color);
		FillRect(hdc, &rect, brush);

		DeleteObject(brush);
		ReleaseDC(hWnd, hdc);
	}

	void Renderer::Shutdown() {
		// Cleanup
	}
	
	void Renderer::DrawQuad(float x, float y, float width, float height, float r, float g, float b) {
		HWND hWnd = GetActiveWindow();
		HDC hdc = GetDC(hWnd);
		COLORREF color = RGB((int)(r * 255), (int)(g * 255), (int)(b * 255));
		HBRUSH brush = CreateSolidBrush(color);

		RECT rect;
		rect.left = (long)x;
		rect.top = (long)y;
		rect.right = (long)(x + width);
		rect.bottom = (long)(y + height);

		FillRect(hdc, &rect, brush);

		DeleteObject(brush);
		ReleaseDC(hWnd, hdc);

	}

	void Renderer::BeginFrame() {

	}
	
	void Renderer::EndFrame() {
		HDC hdc = GetDC(s_WindowHandle);
		RECT rect;
		GetClientRect(s_WindowHandle, &rect);
		BitBlt(hdc, 0, 0, rect.right, rect.bottom, s_BackBufferDC, 0, 0, SRCCOPY);
		ReleaseDC(s_WindowHandle, hdc);
	}
}