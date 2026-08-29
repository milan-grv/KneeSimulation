#include "AppConfig.hpp"
#include <iostream>
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

void AppConfig::printUsage(const char* program_name) {
    if (!program_name)
        return;
    std::cout << "Usage: " << program_name << " --config <path_to_json> [options]\n"
              << "Options:\n"
              << "  --config <path>    Path to input JSON scene file (Required)\n"
              << "  --duration <val>   Total simulation duration in seconds (Default: 1.0)\n"
              << "  --dt <val>         Time step in seconds (Default: 0.001)\n"
              << "  --out <path>       Path to output CSV file (Default: results.csv)\n";
}

AppConfig AppConfig::parse(int argc, char* argv[]) {
    AppConfig config;
    bool has_config = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--config" && i + 1 < argc) {
            config.config_path = argv[++i];
            has_config = true;
        } else if (arg == "--dt" && i + 1 < argc) {
            config.dt = std::stod(argv[++i]);
        } else if (arg == "--duration" && i + 1 < argc) {
            config.duration = std::stod(argv[++i]);
        } else if (arg == "--out" && i + 1 < argc) {
            config.out_path = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            exit(0);
        } else {
            throw std::runtime_error("Unknown or incomplete argument: " + arg);
        }
    }

    if (!has_config) {
        printUsage(argv[0]);
        throw std::invalid_argument("Error: Missing required argument --config.");
    }
    if (!fs::exists(config.config_path)) {
        throw std::invalid_argument("Error: Configuration file does not exist: " + config.config_path);
    }
    if (config.dt <= 0.0 || config.duration <= 0.0) {
        throw std::invalid_argument("Error: --dt and --duration must be positive numbers.");
    }
    return config;
}