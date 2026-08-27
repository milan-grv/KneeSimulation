#include <iostream>
#include "ConfigParser.hpp"

int main() {
    try {
        SceneData scene = ConfigParser::loadScene("config/knee_config.json");

        std::cout << "Loaded " << scene.bones.size() << " bones and " 
                  << scene.ligaments.size() << " ligaments.\n\n";

        for (const auto& bone : scene.bones) {
            std::cout << "[Bone] " << bone->getName() 
                      << " | Mass: " << bone->getMass() << " kg"
                      << " | Initial Z Position: " << bone->getPosition().z() << " m\n";
        }

        for (const auto& lig : scene.ligaments) {
            std::cout << "[Ligament] " << lig->getName()
                      << " | Rest Length: " << lig->getRestLength() << " m"
                      << " | Elongation: " << lig->getElongation() << " m\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}