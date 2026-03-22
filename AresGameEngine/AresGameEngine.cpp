#include <iostream>

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <Windows.h>
#endif

int main(int argc, char* argv[])
{
    std::cout << "--- Game Engine Setup Test ---" << std::endl;

#if defined(_MSVC_LANG) && (_MSVC_LANG >= 202002L)
    std::cout << "[SUCCESS] C++20 (of hoger) gedetecteerd via _MSVC_LANG." << std::endl;
#elif __cplusplus >= 202002L
    std::cout << "[SUCCESS] C++20 (of hoger) gedetecteerd." << std::endl;
#else
    std::cout << "[WARNING] C++ standaard staat nog niet op C++20. Huidige waarde: " << __cplusplus << std::endl;
#endif

    //Check Platform
#ifdef _WIN32
    std::cout << "[PLATFORM] Windows OS gedetecteerd." << std::endl;
    MessageBoxA(NULL, "Linker Error Opgelost!", "Setup Succes", MB_OK | MB_ICONINFORMATION);
#else
    std::cout << "[PLATFORM] Unix/Linux omgeving." << std::endl;
#endif

    std::cout << "\nDruk op Enter om af te sluiten..." << std::endl;
    std::cin.get();

    return 0;
}

