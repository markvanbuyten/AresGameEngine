#pragma once
#include <iostream>
#include <memory>
#include "Window.h"

namespace Ares {
	//Interface which every future game will implement
	class Application {
	public:
		Application();
		virtual ~Application();

		// The core game loop
		void Run();
		void Close() { m_Running = false; }

		//Livecicle of the game
		virtual void OnStart() {}
		virtual void OnUpdate(float deltaTime){}
		virtual void OnShutdown(){}

		// Helper to stop the engine from within the game
		//void Close() { m_Running = false; }

	protected:
		std::unique_ptr<Window> m_Window;
		bool m_Running = true;
	};

	//This the game will have to define to start
	Application* CreateApplication();
}