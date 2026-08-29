#ifndef DATA_EXPORTER_HPP
#define DATA_EXPORTER_HPP

#include <string>
#include <fstream>
#include <vector>
#include <memory>
#include "Bone.hpp"

class DataExporter {
public:
    DataExporter(const std::string& filepath);
    ~DataExporter();

    void open(const std::string& filepath);
    void writeHeader();
    void logFrame(double time, const std::vector<std::shared_ptr<Bone>>& bones);
    void close();
    bool isOpen() const { return file_.is_open(); }

private:
    std::string file_path;
    std::ofstream file_;
};

#endif