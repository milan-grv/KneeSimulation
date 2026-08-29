#ifndef SIMULATION_ENGINE_HPP
#define SIMULATION_ENGINE_HPP

#include "Bone.hpp"
#include "Ligament.hpp"
#include <vector>
#include <memory>
#include <string>
#include <Eigen/Dense>

class SimulationEngine {
public:
    explicit SimulationEngine(const std::string& config_path);

    void step(double dt);

    void run(double duration, double dt);

    const std::vector<std::shared_ptr<Bone>>& getBones() const { return bones; }
private:
    std::vector<std::shared_ptr<Bone>> bones;
    std::vector<std::shared_ptr<Ligament>> ligaments;
    Eigen::Vector3d gravity;
};

#endif