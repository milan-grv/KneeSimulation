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

void Ligament::applyForces() {
    Eigen::Vector3d p_A = boneA->getInsertionPointWorld(siteA);
    Eigen::Vector3d p_B = boneB->getInsertionPointWorld(siteB);

    Eigen::Vector3d dist = p_B - p_A;
    double len = dist.norm();
    if (len <= rest_length)
        return;

    Eigen::Vector3d u = dist.normalized();
    double F_k = stiffness * (len - rest_length);
    //elasticity according to Hook's law

    //global center of mass
    Eigen::Vector3d com_A = boneA->getPosition() + (boneA->getOrientation() * boneA->getCenterOfMass());
    Eigen::Vector3d com_B = boneB->getPosition() + (boneB->getOrientation() * boneB->getCenterOfMass());

    //velocities for A and B
    Eigen::Vector3d v_A = boneA->getLinearVelocity() + boneA->getAngularVelocity().cross(p_A - com_A);
    Eigen::Vector3d v_B = boneB->getLinearVelocity() + boneB->getAngularVelocity().cross(p_B - com_B);
    //relative velocity
    Eigen::Vector3d v_rel = v_B - v_A;
    double v_axial = v_rel.dot(u);
    double F_c = damping * v_axial;

    double F_scalar = std::max(0.0, F_k + F_c);
    //vectors for the force
    Eigen::Vector3d F_onA = F_scalar * u;
    Eigen::Vector3d F_onB = -F_scalar * u;
    
    boneA->applyForce(F_onA, p_A);
    boneB->applyForce(F_onB, p_B);
}