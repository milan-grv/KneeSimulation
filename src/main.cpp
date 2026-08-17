#include <iostream>
#include <Eigen/Dense>
#include <nlohmann/json.hpp>

int main() {
    std::cout << "Knee Simulation core initialisation." << std::endl;
    
    Eigen::Vector3d joint_position(0.0, 10.5, -4.2);
    std::cout << "[Eigen Test] Initial Joint Position (x, y, z):\n" 
              << joint_position.transpose() << std::endl;
    
    nlohmann::json test_config = {
        {"project", "Knee Reconstruction"},
        {"status", "Phase 1 Verified"},
        {"max_force_N", 2500.0}
    };
    std::cout << "\n[JSON Test] Config JSON Output:\n" 
              << test_config.dump(2) << std::endl;
    
    std::cout << "\nOK" << std::endl;
    return 0;
}