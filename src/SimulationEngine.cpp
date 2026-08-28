#include "SimulationEngine.hpp"
#include "ConfigParser.hpp"
#include "Integrator.hpp"
#include <iostream>
#include <iomanip>

double gravity_val = -9.81;
double zero_val = 0.0;
int steps_cnt = 10;

SimulationEngine::SimulationEngine(const std::string& config_path) {
    SceneData scene = ConfigParser::loadScene(config_path);
    bones = scene.bones;
    ligaments = scene.ligaments;
    
    gravity = Eigen::Vector3d(zero_val, zero_val, gravity_val);
}

void SimulationEngine::step(double dt) {
    //gravity for the bones
    for (auto& bone : bones) {
        Eigen::Vector3d pos = bone->getPosition();
        Eigen::Vector3d com = bone->getCenterOfMass();
        auto rot = bone->getOrientation();
        
        Eigen::Vector3d global_com = pos + (rot * com).eval();
        
        Eigen::Vector3d fg = gravity * bone->getMass();
        
        bone->applyForce(fg, global_com);
    }

    //ligament forces
    for (auto& ligament : ligaments) {
        ligament->applyForces();
    }

    //moving the bones
    for (auto& bone : bones) {
        Integrator::step(bone, dt);
    }
}

void SimulationEngine::run(double duration, double dt) {
    int total_steps = static_cast<int>(duration / dt);
    int print_interval = total_steps / steps_cnt;
    if (print_interval == 0) print_interval = 1;

    std::cout << "========================================" << std::endl;
    std::cout << "Starting Simulation: " << duration << "s (dt = " << dt << "s)" << std::endl;
    std::cout << "========================================\n" << std::endl;

    for (int i = 0; i <= total_steps; ++i) {
        if (i % print_interval == 0) {
            double current_time = i * dt;
            std::cout << "--- Time: " << std::fixed << std::setprecision(3) << current_time << " s ---\n";
            for (const auto& bone : bones) {
                std::cout << std::left << std::setw(8) << bone->getName() 
                          << " | Z-Pos: " << std::setw(8) << bone->getPosition().z() << " m"
                          << " | Z-Vel: " << std::setw(8) << bone->getLinearVelocity().z() << " m/s\n";
            }
            std::cout << std::endl;
        }
        step(dt);
    }
    
    std::cout << "Simulation finished successfully!" << std::endl;
}