#include "Bone.hpp"

Bone::Bone(const std::string& name, double mass,
           const Eigen::Vector3d& mass_cntr, const Eigen::Matrix3d& inertia)
    : name(name),
      mass(mass),
      center_of_mass(mass_cntr),
      inertia_tensor(inertia),
      position(Eigen::Vector3d::Zero()),
      orientation(Eigen::Matrix3d::Identity()) {}

const std::string& Bone::getName() const {
    return name;
}

double Bone::getMass() const {
    return mass;
}

const Eigen::Matrix3d& Bone::getInertiaTensor() const {
    return inertia_tensor;
}

const Eigen::Vector3d& Bone::getPosition() const {
    return position;
}

const Eigen::Matrix3d& Bone::getOrientation() const {
    return orientation;
}

void Bone::setPosition(const Eigen::Vector3d& pos) {
    position = pos;
}

void Bone::setOrientation(const Eigen::Matrix3d& rot) {
    orientation = rot;
}

void Bone::addInsertionPoint(const std::string& point_name,
                             const Eigen::Vector3d& local_pos) {
    insertion_points[point_name] = local_pos;
}

Eigen::Vector3d Bone::getInsertionPointLocal(const std::string& point_name) const {
    auto it = insertion_points.find(point_name);
    if (it == insertion_points.end()) {
        throw std::runtime_error("Insertion point not found: " + point_name);
    }
    return it->second;
}

Eigen::Vector3d Bone::getInsertionPointWorld(const std::string& point_name) const {
    Eigen::Vector3d local_pos = getInsertionPointLocal(point_name);
    return position + (orientation * local_pos);
}

