#include <iostream>
#include "SimulationEngine.hpp"

int main() {
    try {
        SimulationEngine engine("config/knee_config.json");

        engine.run(1.0, 0.001);
    } catch (const std::exception& e) {
        std::cerr << "Fatal Simulation Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}