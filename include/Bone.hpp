#ifndef BONE_HPP
#define BONE_HPP

#include <string>
#include <unordered_map>
#include <stdexcept>
#include <Eigen/Dense>

class Bone {
    public:
    Bone(const std::string& name, double mass,
         const Eigen::Vector3d& mass_cntr, const Eigen::Matrix3d& inertia);
    
    const std::string& getName() const;
    double getMass() const;
    const Eigen::Vector3d& getCenterOfMass() const;
    const Eigen::Matrix3d& getInertiaTensor() const;
    const Eigen::Vector3d& getPosition() const;
    const Eigen::Matrix3d& getOrientation() const;
    const Eigen::Vector3d& getLinearVelocity() const;
    const Eigen::Vector3d& getAngularVelocity() const;
    const Eigen::Vector3d& getForceAccumulator() const;
    const Eigen::Vector3d& getTorqueAccumulator() const;


    void setPosition(const Eigen::Vector3d& pos);
    void setOrientation(const Eigen::Matrix3d& rot);
    void setLinearVelocity(const Eigen::Vector3d& vel);
    void setAngularVelocity(const Eigen::Vector3d& vel);

    void addInsertionPoint( const std::string& point_name,
                            const Eigen::Vector3d& local_pos);
    Eigen::Vector3d getInsertionPointLocal(const std::string& point_name) const;
    Eigen::Vector3d getInsertionPointWorld(const std::string& point_name) const;
    
    
    void resetAccumulators();
    void applyForce( const Eigen::Vector3d& force,
                     const Eigen::Vector3d& point_in_world);

    private:
    double mass; //kg
    std::string name;
    Eigen::Vector3d center_of_mass;
    Eigen::Matrix3d inertia_tensor;
    Eigen::Vector3d position;
    Eigen::Matrix3d orientation;
    std::unordered_map<std::string, Eigen::Vector3d> insertion_points;
    Eigen::Vector3d linear_velocity;
    Eigen::Vector3d angular_velocity;
    Eigen::Vector3d force_accumulator;
    Eigen::Vector3d torque_accumulator;
};

#endif