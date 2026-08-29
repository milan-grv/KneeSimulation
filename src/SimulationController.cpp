#include "SimulationController.hpp"
#include <iostream>
#include <iomanip>

SimulationController::SimulationController(const AppConfig& config)
    : config_(config), 
      engine_(config.config_path), 
      exporter_(config.out_path) {}

void SimulationController::run() {
    int total_steps = static_cast<int>(config_.duration / config_.dt);
    int print_interval = total_steps / 10;
    if (print_interval == 0) print_interval = 1;

    std::cout << "========================================\n";
    std::cout << "Starting Controlled Simulation\n";
    std::cout << "Config:   " << config_.config_path << "\n";
    std::cout << "Export:   " << config_.out_path << "\n";
    std::cout << "Duration: " << config_.duration << "s (dt = " << config_.dt << "s)\n";
    std::cout << "========================================\n\n";

    exporter_.logFrame(0.0, engine_.getBones());

    //main cycle
    for (int step = 1; step <= total_steps; ++step) {
        double current_time = step * config_.dt;

        engine_.step(config_.dt);

        exporter_.logFrame(current_time, engine_.getBones());

        if (step % print_interval == 0) {
            std::cout << "Progress: " << std::fixed << std::setprecision(1) 
                      << (double)step / total_steps * 100.0 << "% ("
                      << std::setprecision(3) << current_time << " s)\n";
        }
    }

    exporter_.close();
    std::cout << "\nSimulation completed successfully! Data saved to: " << config_.out_path << std::endl;
}