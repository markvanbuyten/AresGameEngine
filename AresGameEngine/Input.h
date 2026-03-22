#pragma once

namespace Ares {
	class Input {
	public:
		// Returns true if the key is currently held down
		static bool IsKeyPressed(int keycode);

		// Return true if the mouse button is currently held down
		static bool IsMouseButtonPressed(int button);

		static float GetMouseX();
		static float GetMouseY();
	};
}