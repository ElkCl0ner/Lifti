#include "Application.hpp"
#include "NiftiData.hpp"

int main(int argc, char* argv[]) {

    Application& app = Application::getInstance();
    NiftiData niftiData(argv[1]);
    app.setNiftiData(niftiData);
    app.start();

    return 0;
}
