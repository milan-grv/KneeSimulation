#ifndef DATA_EXPORTER_HPP
#define DATA_EXPORTER_HPP

#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include "Bone.hpp"
#include "Ligament.hpp"

class DataExporter {
public:
    DataExporter(const std::string& bones_path, const std::string& ligs_path);
    ~DataExporter();

    void logBones(double time, const std::vector<std::shared_ptr<Bone>>& bones);
    void logLigaments(double time, const std::vector<std::shared_ptr<Ligament>>& ligaments);

private:
    std::ofstream bones_file_;
    std::ofstream ligs_file_;
};

#endif