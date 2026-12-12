#include "ConsoleUI.hpp"
#include "Planner.hpp"
#include "Storage.hpp"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        Planner planner;
        Storage storage("planner.txt");
        ConsoleUI ui(planner, storage);
        ui.run();
    } catch (const std::exception& e) {
        std::cout << "Критическая ошибка: " << e.what() << "\n";
    }
    return 0;
}