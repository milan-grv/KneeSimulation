#ifndef INTEGRATOR_HPP
#define INTEGRATOR_HPP

#include "Bone.hpp"
#include <memory>

// dt - delta time
class Integrator {
public:
    static void step(std::shared_ptr<Bone> bone, double dt);

private:
    static void updateLinearDynamics(std::shared_ptr<Bone> bone, double dt);
    static void updateAngularDynamics(std::shared_ptr<Bone> bone, double dt);
};

#endif