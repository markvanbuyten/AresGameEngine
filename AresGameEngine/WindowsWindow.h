#pragma once
#include "Window.h"
#define WIN32_LEAN_AAND_MEAN
#include <windows.h>

namespace Ares {
	class WindowsWindow : public Window {
	public:
		struct WindowData {
			std::string Title;
			unsigned int Width, Height;
			EventCallbackFn EventCallback;
		};

		WindowsWindow(const WindowProps& props);
		virtual ~WindowsWindow();

		void OnUpdate() override;

		unsigned int GetWidth() const override { return m_Data.Width; }
		unsigned int GetHeight() const override { return m_Data.Height; }

		// This allows the Application to set the function to call on events
		void SetEventCallback(const EventCallbackFn& callback) override { m_Data.EventCallback = callback; }

		WindowsWindow::WindowData& GetInternalData() { return m_Data; }

	private:
		virtual void Init(const WindowProps& props);
		virtual void Shutdown();

		HWND m_Window; //The Holdon to the Windows window

		

		WindowData m_Data;
	};
}
