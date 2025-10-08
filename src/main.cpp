#include <filesystem>
#include <iostream>

#include "Application.hpp"
#include "NiftiData.hpp"

void printUsage(const char* argv0)
{
    std::cout << "Usage: " << argv0 << " [path]" << std::endl;
}

void printHelpMessage(const char* argv0)
{}

int main(int argc, char* argv[]) {

    Application& app = Application::getInstance();

    std::filesystem::path path(argv[1]);
    try
    {
        if (std::filesystem::is_regular_file(path))
        {
            app.sidebarLayer->setCWD(path.parent_path().string());
            if (!app.sidebarLayer->selectNiftiFile(path.filename().string()))
            {
                app.sidebarLayer->selectFirstNiftiFile();
            }
        }
        else if (std::filesystem::is_directory(path))
        {
            app.sidebarLayer->setCWD(path.string());
            app.sidebarLayer->selectFirstNiftiFile();
        }
        else
        {
            throw std::exception();
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << "Invalid path...\n";
        printUsage(argv[0]);
        return 1;
    }

    app.start();

    return 0;
}
