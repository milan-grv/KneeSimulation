#include "SimulationEngine.hpp"
#include "ConfigParser.hpp"
#include "Integrator.hpp"
#include <stdexcept>

SimulationEngine::SimulationEngine(const std::string& config_path) {
    SceneData scene = ConfigParser::loadScene(config_path);
    
    bones = scene.bones;
    ligaments = scene.ligaments;

    if (bones.empty()) {
        throw std::runtime_error("Failed to load scene or no bones found in: " + config_path);
    }
}

void SimulationEngine::step(double dt) {
    for (auto& bone : bones) {
        bone->resetAccumulators();
    }

    for (auto& lig : ligaments) {
        lig->applyForces();
    }

    for (auto& bone : bones) {
        Integrator::step(bone, dt);
    }
}