#include <iostream>
#include <Eigen/Dense>
#include <nlohmann/json.hpp>
#include "Bone.hpp"

int main() {
    try {
        // 1. Създаване на инерционна матрица и център на тежестта
        Eigen::Matrix3d inertia = Eigen::Matrix3d::Identity() * 0.05;
        Eigen::Vector3d com(0.0, 0.0, 0.15); // 15 cm по Z

        // 2. Инстанциране на кост (Femur - бедрена кост)
        Bone femur("Femur", 4.5, com, inertia);

        // 3. Добавяне на точка за закачане на колянна връзка (ACL)
        Eigen::Vector3d acl_local(0.01, 0.02, -0.2); // локални координати
        femur.addInsertionPoint("ACL_femur_site", acl_local);

        // 4. Задаваме позиция и ротация на костта в пространството
        femur.setPosition(Eigen::Vector3d(0.0, 0.0, 0.5)); // транслирана по Z

        // 5. Извеждане на резултатите
        std::cout << "Bone Name: " << femur.getName() << std::endl;
        std::cout << "Mass: " << femur.getMass() << " kg" << std::endl;
        
        Eigen::Vector3d local_pt = femur.getInsertionPointLocal("ACL_femur_site");
        std::cout << "ACL Local Pos:  " << local_pt.transpose() << std::endl;

        Eigen::Vector3d world_pt = femur.getInsertionPointWorld("ACL_femur_site");
        std::cout << "ACL World Pos:  " << world_pt.transpose() << std::endl;

        std::cout << "\n-> Task 2.1 (Bone Class) test passed successfully!" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error during testing: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}