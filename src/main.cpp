#include "Application.hpp"
#include "NiftiData.hpp"

int main(int argc, char* argv[]) {

    Application& app = Application::getInstance();
    app.filepath = argv[1];
    app.start();

    return 0;
}
