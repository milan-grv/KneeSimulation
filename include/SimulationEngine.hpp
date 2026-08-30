#ifndef SIMULATION_ENGINE_HPP
#define SIMULATION_ENGINE_HPP

#include <vector>
#include <memory>
#include <string>
#include "Bone.hpp"
#include "Ligament.hpp"

class SimulationEngine {
public:
    explicit SimulationEngine(const std::string& config_path);
    void step(double dt);

    const std::vector<std::shared_ptr<Bone>>& getBones() const { return bones; }
    const std::vector<std::shared_ptr<Ligament>>& getLigaments() const { return ligaments; }

private:
    std::vector<std::shared_ptr<Bone>> bones;
    std::vector<std::shared_ptr<Ligament>> ligaments;
};

#endif