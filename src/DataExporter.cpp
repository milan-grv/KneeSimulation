#include "DataExporter.hpp"
#include <iostream>
#include <iomanip>
#include <stdexcept>

DataExporter::DataExporter(const std::string& filepath) {
    open(filepath);
}

DataExporter::~DataExporter() {
    close();
}

void DataExporter::open(const std::string& filepath) {
    file_path = filepath;
    file_.open(file_path);

    if (!file_.is_open()) {
        throw std::runtime_error("Error: Could not create or open output file: " + file_path);
    }
    writeHeader();
}

void DataExporter::writeHeader() {
    if (file_.is_open()) {
        file_ << "time,bone_name,pos_x,pos_y,pos_z,vel_x,vel_y,vel_z\n";
    }
}

void DataExporter::logFrame(double time, const std::vector<std::shared_ptr<Bone>>& bones) {
    if (!file_.is_open()) return;

    file_ << std::fixed << std::setprecision(6);

    for (const auto& bone : bones) {
        const auto& pos = bone->getPosition();
        const auto& vel = bone->getLinearVelocity();

        file_ << time << ","
              << bone->getName() << ","
              << pos.x() << "," << pos.y() << "," << pos.z() << ","
              << vel.x() << "," << vel.y() << "," << vel.z() << "\n";
    }
}

void DataExporter::close() {
    if (file_.is_open()) {
        file_.flush();
        file_.close();
    }
}