#include "Bone.hpp"

Bone::Bone(const std::string& name, double mass,
           const Eigen::Vector3d& mass_cntr, const Eigen::Matrix3d& inertia)
    : name(name),
      mass(mass),
      center_of_mass(mass_cntr),
      inertia_tensor(inertia),
      position(Eigen::Vector3d::Zero()),
      linear_velocity(Eigen::Vector3d::Zero()),
      angular_velocity(Eigen::Vector3d::Zero()),
      force_accumulator(Eigen::Vector3d::Zero()),
      torque_accumulator(Eigen::Vector3d::Zero()),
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

const Eigen::Vector3d& Bone::getCenterOfMass() const {
    return center_of_mass;
}

const Eigen::Vector3d& Bone::getLinearVelocity() const {
    return linear_velocity;
}

const Eigen::Vector3d& Bone::getAngularVelocity() const {
    return angular_velocity;
}

const Eigen::Vector3d& Bone::getForceAccumulator() const {
    return force_accumulator;
}

const Eigen::Vector3d& Bone::getTorqueAccumulator() const {
    return torque_accumulator;
}

void Bone::setPosition(const Eigen::Vector3d& pos) {
    position = pos;
}

void Bone::setOrientation(const Eigen::Matrix3d& rot) {
    orientation = rot;
}

void Bone::setLinearVelocity(const Eigen::Vector3d& vel) {
    linear_velocity = vel;
}

void Bone::setAngularVelocity(const Eigen::Vector3d& vel) {
    angular_velocity = vel;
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

void Bone::resetAccumulators() {
    force_accumulator.setZero();
    torque_accumulator.setZero();
}

void Bone::applyForce(  const Eigen::Vector3d& force,
                        const Eigen::Vector3d& point_in_world) {
    force_accumulator += force;
    Eigen::Vector3d global_com = position + (orientation * center_of_mass).eval();
    Eigen::Vector3d r = point_in_world - global_com; //shoulder force
    torque_accumulator += r.cross(force); //cross product
}