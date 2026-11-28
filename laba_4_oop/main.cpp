#include "Application.h"
#include <iostream>

/* вместо вектора фигур, хранить стейты фигур, выделять фигуры после разгрупировки фигур, если что экзекьют команд лежит в кнопке */

int main(int argc, char* argv[]) {

    Application& app = Application::GetInstance();

    if (!app.Initialize(argc, argv)) {
        std::cerr << "Failed to initialize application." << std::endl;
        return EXIT_FAILURE;
    }

    app.Run();

    return EXIT_SUCCESS;
}