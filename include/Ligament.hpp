#ifndef LIGAMENT_HPP
#define LIGAMENT_HPP

#include <string>
#include <memory>
#include "Bone.hpp"

class Ligament {
public:
    Ligament(const std::string& name,
             std::shared_ptr<Bone> boneA, const std::string& siteA,
             std::shared_ptr<Bone> boneB, const std::string& siteB,
             double rest_length, double stiffness, double damping);

    const std::string& getName() const;
    double getRestLength() const;
    double getStiffness() const;
    double getDamping() const;

    double getCurrentLength() const;
    double getElongation() const;

    Eigen::Vector3d getPointAWorld() const;
    Eigen::Vector3d getPointBWorld() const;

    void applyForces();

private:
    std::string name;
    std::shared_ptr<Bone> boneA;
    std::string siteA;
    std::shared_ptr<Bone> boneB;
    std::string siteB;

    double rest_length;
    double stiffness;
    double damping;
};

#endif