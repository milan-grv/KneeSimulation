#include <iostream>
#include "AppConfig.hpp"
#include "SimulationController.hpp"

int main(int argc, char* argv[]) {
    try {
        AppConfig config = AppConfig::parse(argc, argv);

        SimulationController controller(config);
        controller.run();

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}