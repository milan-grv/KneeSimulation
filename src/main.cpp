#include <iostream>
#include "AppConfig.hpp"
#include "SimulationEngine.hpp"

int main(int argc, char* argv[]) {
    try {
        AppConfig config = AppConfig::parse(argc, argv);

        SimulationEngine engine(config.config_path);
        engine.run(config.duration, config.dt);

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}