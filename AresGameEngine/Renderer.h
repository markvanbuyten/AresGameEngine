#pragma once

namespace Ares {
	class Renderer {
	public:
		// Standard initialization
		static void Init(HWND hWnd);

		static void BeginFrame();
		static void EndFrame();
		// Clears the screen with a specific color (RGBA)
		static void Clear(float r, float g, float b);

		static void DrawQuad(float x, float y, float width, float height, float r, float g, float b);

		static void Shutdown();

		
	};
}