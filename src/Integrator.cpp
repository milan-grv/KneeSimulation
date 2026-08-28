#include "Integrator.hpp"
#include <Eigen/Geometry>

void Integrator::step(std::shared_ptr<Bone> bone, double dt) {
    if (bone->getMass() <= 0.0) {
        bone->resetAccumulators();
        return; 
    }

    updateLinearDynamics(bone, dt);
    updateAngularDynamics(bone, dt);
    bone->resetAccumulators();
}

void Integrator::updateLinearDynamics(std::shared_ptr<Bone> bone, double dt) {
    Eigen::Vector3d force = bone->getForceAccumulator();
    Eigen::Vector3d lin_vel = bone->getLinearVelocity();
    Eigen::Vector3d pos = bone->getPosition();

    Eigen::Vector3d lin_acc = force / bone->getMass();
    
    lin_vel += lin_acc * dt;
    pos += lin_vel * dt;

    bone->setLinearVelocity(lin_vel);
    bone->setPosition(pos);
}

void Integrator::updateAngularDynamics(std::shared_ptr<Bone> bone, double dt) {
    Eigen::Vector3d torque = bone->getTorqueAccumulator();
    Eigen::Vector3d ang_vel = bone->getAngularVelocity();
    Eigen::Matrix3d R = bone->getOrientation();
    Eigen::Matrix3d I_body = bone->getInertiaTensor();

    Eigen::Matrix3d I_world = R * I_body * R.transpose();

    Eigen::Vector3d gyro = ang_vel.cross(I_world * ang_vel);
    Eigen::Vector3d ang_acc = I_world.inverse() * (torque - gyro);

    ang_vel += ang_acc * dt;
    bone->setAngularVelocity(ang_vel);

    double angle = ang_vel.norm() * dt;
    if (angle > 1e-6) {
        Eigen::Vector3d axis = ang_vel.normalized();
        Eigen::AngleAxisd delta_R(angle, axis);
        
        R = delta_R.toRotationMatrix() * R;
        bone->setOrientation(R);
    }
}