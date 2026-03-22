#pragma once
#include <iostream>
#include <memory>

namespace Ares {
	//Interface which every future game will implement
	class Application {
	public:
		Application() = default;
		virtual ~Application() = default;

		//Livecicle of the game
		virtual void OnStart() {}
		virtual void OnUpdate(float deltaTime){}
		virtual void OnShutdown(){}

		void Run() {
			OnStart();
			std::cout << "Ares Egine: Game Loop started..." << std::endl;

			//Here later the Win32/Linux Message loop will come
			m_Running = true;
			while (m_Running) {
				//for the moment just a simple stop-condition to test
				OnUpdate(0.016f); //Dummy 60fps delta
				m_Running = false;
			}

			OnShutdown();
		}

	protected:
		bool m_Running = false;
	};

	//This the game will have to define to start
	std::unique_ptr<Application> CreateApplication();
}