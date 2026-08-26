#include <iostream>
#include <memory>
#include "Bone.hpp"
#include "Ligament.hpp"

int main() {
    //Ligament test

    try {
        //two bones
        auto femur = std::make_shared<Bone>("Femur", 4.5, 
            Eigen::Vector3d::Zero(), Eigen::Matrix3d::Identity());
        auto tibia = std::make_shared<Bone>("Tibia", 3.0, 
            Eigen::Vector3d::Zero(), Eigen::Matrix3d::Identity());

        //insertion points
        femur->addInsertionPoint("ACL_femur", Eigen::Vector3d(0.0, 0.0, -0.2));
        tibia->addInsertionPoint("ACL_tibia", Eigen::Vector3d(0.0, 0.0, 0.2));

        //move bones
        femur->setPosition(Eigen::Vector3d(0.0, 0.0, 0.5));
        tibia->setPosition(Eigen::Vector3d(0.0, 0.0, 0.0));

        //attach with ligament
        Ligament acl("ACL", femur, "ACL_femur", tibia, "ACL_tibia", 0.08, 1500.0, 10.0);

        //test
        std::cout << "Ligament Name: " << acl.getName() << std::endl;
        std::cout << "Rest Length:    " << acl.getRestLength() << " m" << std::endl;
        std::cout << "Current Length: " << acl.getCurrentLength() << " m" << std::endl;
        std::cout << "Elongation:     " << acl.getElongation() << " m" << std::endl;

        std::cout << "\n ligament class successfull" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}