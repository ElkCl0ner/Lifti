#include <cassert>
#include <filesystem>
#include <iostream>

#include "Application.hpp"
#include "NiftiData.hpp"

//==============================================================
// Helper functions - Print Help
//==============================================================
void printUsage(const char* argv0)
{
    std::cout << "Usage: " << argv0 << " [path]" << std::endl;
}

void printHelpMessage(const char* argv0)
{}

//==============================================================
// Application initializers
//==============================================================
void initWithDir(Application& app, const std::filesystem::path& path)
{
    app.sidebarLayer->setCWD(path.string());

    if (app.sidebarLayer->selectFirstNiftiFile())
    {
        app.niftiViewLayer->enable();
        return;
    }
}

void initWithFile(Application& app, const std::filesystem::path& path)
{
    app.sidebarLayer->setCWD(path.parent_path().string());

    if (app.sidebarLayer->selectNiftiFile(path.filename().string()))
    {
        app.niftiViewLayer->enable();
        return;
    }

    if (app.sidebarLayer->selectFirstNiftiFile())
    {
        app.niftiViewLayer->enable();
        return;
    }
}

//==============================================================
// Main
//==============================================================
int main(int argc, char* argv[]) {

    if (argc > 2)
    {
        printUsage(argv[0]);
        return 1;
    }

    Application& app = Application::getInstance();

    if (argc == 2)
    {
        std::filesystem::path path(argv[1]);
        try
        {
            if (std::filesystem::is_directory(path))
            {
                initWithDir(app, path);
            }
            else if (std::filesystem::is_regular_file(path))
            {
                initWithFile(app, path);
            }
            else
            {
                throw std::exception();
            }
        }
        catch(const std::runtime_error& e)
        {
            std::cerr << e.what() << std::endl;
            return 1;
        }
        catch(const std::exception& e)
        {
            std::cerr << "Invalid path...\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    app.start();

    return 0;

}
