#include "DataExporter.hpp"
#include <stdexcept>
#include <iomanip>

DataExporter::DataExporter(const std::string& bones_path, const std::string& ligs_path) {
    bones_file_.open(bones_path);
    if (!bones_file_.is_open()) {
        throw std::runtime_error("Failed to open bones output file: " + bones_path);
    }
    bones_file_ << "time,bone_name,pos_x,pos_y,pos_z,vel_x,vel_y,vel_z\n";

    ligs_file_.open(ligs_path);
    if (!ligs_file_.is_open()) {
        throw std::runtime_error("Failed to open ligaments output file: " + ligs_path);
    }
    ligs_file_ << "time,ligament_name,force,p1_x,p1_y,p1_z,p2_x,p2_y,p2_z\n";
}

DataExporter::~DataExporter() {
    if (bones_file_.is_open()) bones_file_.close();
    if (ligs_file_.is_open()) ligs_file_.close();
}

void DataExporter::logBones(double time, const std::vector<std::shared_ptr<Bone>>& bones) {
    bones_file_ << std::fixed << std::setprecision(6);
    for (const auto& bone : bones) {
        const auto& pos = bone->getPosition();
        const auto& vel = bone->getLinearVelocity();
        bones_file_ << time << "," << bone->getName() << ","
                    << pos.x() << "," << pos.y() << "," << pos.z() << ","
                    << vel.x() << "," << vel.y() << "," << vel.z() << "\n";
    }
}

void DataExporter::logLigaments(double time, const std::vector<std::shared_ptr<Ligament>>& ligaments) {
    ligs_file_ << std::fixed << std::setprecision(6);
    for (const auto& lig : ligaments) {
        double elongation = lig->getElongation();
        double force = (elongation > 0.0) ? (lig->getStiffness() * elongation) : 0.0;
        
        auto p1 = lig->getPointAWorld();
        auto p2 = lig->getPointBWorld();
        
        ligs_file_ << time << "," << lig->getName() << "," << force << ","
                   << p1.x() << "," << p1.y() << "," << p1.z() << ","
                   << p2.x() << "," << p2.y() << "," << p2.z() << "\n";
    }
}