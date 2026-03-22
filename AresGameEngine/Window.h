#pragma once
#include <string>
#include <functional>

namespace Ares {
	struct WindowProps {
		std::string Title;
		uint32_t Width;
		uint32_t Height;

		WindowProps(const std::string& title = "Ares Engine", uint32_t width = 1280, uint32_t height = 720) : Title(title), Width(width), Height(height){}
	};
	// A simple function pointer type for our events
	using EventCallbackFn = std::function<void()>;

	//Interface for a Window (Abstract)
	class Window {
	public:
		virtual ~Window() {}
		virtual void OnUpdate() = 0;
		virtual uint32_t GetWidth() const = 0;
		virtual uint32_t GetHeight() const = 0;

		//The "Factory" methode which we will implement per Platform
		static Window* Create(const WindowProps& props = WindowProps());

		virtual void SetEventCallback(const EventCallbackFn& callback) = 0;
	};
}