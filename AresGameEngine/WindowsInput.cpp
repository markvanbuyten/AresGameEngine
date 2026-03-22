#include "Input.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace Ares {
	bool Input::IsKeyPressed(int keycode) {
		// GetAsyncKeysState checks the real-time state of the physical key
		auto state = GetAsyncKeyState(keycode);
		return (state & 0x8000) != 0;
	}

	bool Input::IsMouseButtonPressed(int button) {
		auto state = GetAsyncKeyState(button);
		return (state & 0x8000) != 0;
	}

	// Note: Mouse position requires a bit more Win32 logic later
	float Input::GetMouseX() { return 0.0f; }
	float Input::GetMouseY() { return 0.0f; }
}