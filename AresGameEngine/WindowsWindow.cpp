#include "WindowsWindow.h"

namespace Ares {
	// Global variable to keep track of window registration
	static bool s_WindowClassRegistered = false;

	// Window Procedure: Handles events from Windows (close, resize, etc.)
	LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
		// Retrieve our WindowsWindow object from the HWMD
		WindowsWindow* window = (WindowsWindow*)GetWindowLongPtr(hWnd, GWLP_USERDATA);

	switch (uMsg) {
		case WM_NCCREATE: {
			// Store our object pointer during creation
			CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
			SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)pCreate->lpCreateParams);
			break;
		}

		case WM_CLOSE: {
			// Trigger the callback we set in the Application!
			if (window) {
				// Access the data directly 
				auto& data = window->GetInternalData();
				if (data.EventCallback) {
					data.EventCallback();
				}
			}
				return 0;
		}
		case WM_DESTROY: {
			PostQuitMessage(0);
			return 0;
		}
	}
	return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}

	// The Factory Method: This decides which window type to create
	Window* Window::Create(const WindowProps& props) {
		return new WindowsWindow(props);
	}

	WindowsWindow::WindowsWindow(const WindowProps& props) {
		Init(props);
	}

	WindowsWindow::~WindowsWindow() {
		Shutdown();
	}

	void WindowsWindow::Init(const WindowProps& props) {
		m_Data.Title = props.Title;
		m_Data.Width = props.Width;
		m_Data.Height = props.Height;

		HINSTANCE instance = GetModuleHandle(NULL);

		// 1. Register the Window Class (only once)
		if (!s_WindowClassRegistered) {
			WNDCLASSEX wc = { 0 };
			wc.cbSize = sizeof(WNDCLASSEX);
			wc.lpfnWndProc = WindowProc;
			wc.hInstance = instance;
			wc.lpszClassName = L"AresWindowClass";
			wc.hCursor = LoadCursor(NULL, IDC_ARROW);

			RegisterClassEx(&wc);
			s_WindowClassRegistered = true;
		}

		// 2. Create the Window
		// We use wide strings(L"") because Win32 prefers Unicode
		m_Window = CreateWindowEx(
			0,
			L"AresWindowClass",
			L"Ares Game Egine",
			WS_OVERLAPPEDWINDOW,
			CW_USEDEFAULT, CW_USEDEFAULT,
			m_Data.Width, m_Data.Height,
			NULL, NULL, instance, this
		);

		if (m_Window) {
			ShowWindow(m_Window, SW_SHOW);
		}
	}

	void WindowsWindow::OnUpdate() {
		// Poll for Windows messages (input, close, etc.)
		MSG msg;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	void WindowsWindow::Shutdown() {
		if (m_Window) {
			DestroyWindow(m_Window);
		}
	}
}