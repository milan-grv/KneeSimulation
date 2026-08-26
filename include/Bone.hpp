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
    
    void setPosition(const Eigen::Vector3d& pos);
    void setOrientation(const Eigen::Matrix3d& rot);

    void addInsertionPoint( const std::string& point_name,
                            const Eigen::Vector3d& local_pos);
    Eigen::Vector3d getInsertionPointLocal(const std::string& point_name) const;
    Eigen::Vector3d getInsertionPointWorld(const std::string& point_name) const;

    private:
    double mass; //kg
    std::string name;
    Eigen::Vector3d center_of_mass;
    Eigen::Matrix3d inertia_tensor;
    Eigen::Vector3d position;
    Eigen::Matrix3d orientation;
    std::unordered_map<std::string, Eigen::Vector3d> insertion_points;
};

#endif