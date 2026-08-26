#include "Ligament.hpp"
#include <stdexcept>

Ligament::Ligament(const std::string& name,
                   std::shared_ptr<Bone> boneA, const std::string& siteA,
                   std::shared_ptr<Bone> boneB, const std::string& siteB,
                   double rest_length, double stiffness, double damping)
    : name(name),
      boneA(boneA), siteA(siteA),
      boneB(boneB), siteB(siteB),
      rest_length(rest_length),
      stiffness(stiffness),
      damping(damping) {
    if (!boneA || !boneB) {
        throw std::invalid_argument("Ligament bones cannot be nullptr.");
    }
}

const std::string& Ligament::getName() const {
    return name;
}

double Ligament::getRestLength() const {
    return rest_length;
}

double Ligament::getStiffness() const {
    return stiffness;
}

double Ligament::getDamping() const {
    return damping;
}

Eigen::Vector3d Ligament::getPointAWorld() const {
    return boneA->getInsertionPointWorld(siteA);
}

Eigen::Vector3d Ligament::getPointBWorld() const {
    return boneB->getInsertionPointWorld(siteB);
}

double Ligament::getCurrentLength() const {
    Eigen::Vector3d posA = getPointAWorld();
    Eigen::Vector3d posB = getPointBWorld();
    return (posB - posA).norm(); //euclidian distance
}

double Ligament::getElongation() const {
    return getCurrentLength() - rest_length;
}