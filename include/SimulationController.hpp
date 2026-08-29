#ifndef SIMULATION_CONTROLLER_HPP
#define SIMULATION_CONTROLLER_HPP

#include "AppConfig.hpp"
#include "SimulationEngine.hpp"
#include "DataExporter.hpp"

class SimulationController {
public:
    explicit SimulationController(const AppConfig& config);
    void run();

private:
    AppConfig config_;
    SimulationEngine engine_;
    DataExporter exporter_;
};

#endif 