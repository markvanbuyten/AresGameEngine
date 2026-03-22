#include "AresEngine.h"
#include "Renderer.h"

namespace Ares {
	Application::Application() {
		// Create the window using our factory method
		m_Window = std::unique_ptr<Window>(Window::Create());

		// Bind the window close event to our m_Running variable
		// We use a lmbda funtion[this(){ ... }
		m_Window->SetEventCallback([this]() {
			m_Running = false;
			});
	}

	Application::~Application() {
		// Window is automatically cleaned up by unique_ptr
	}

	void Application::Run() {
		OnStart();
		std::cout << "Ares Egine: Game Loop started..." << std::endl;

		//Here later the Win32/Linux Message loop will come
		
		while (m_Running) {
			
			m_Window->OnUpdate();

			Renderer::BeginFrame();
			Renderer::Clear(0.1f, 0.1f, 0.1f);

			
			OnUpdate(0.016f);
			
			Renderer::EndFrame();
		}

		OnShutdown();
	}

}