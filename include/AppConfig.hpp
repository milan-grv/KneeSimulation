#ifndef APP_CONFIG_HPP
#define APP_CONFIG_HPP

#include <string>

struct AppConfig {
    std::string config_path;
    std::string out_path = "results.csv";
    double duration = 1.0;
    double dt = 0.001;

    static AppConfig parse(int argc, char* argv[]);
    static void printUsage(const char* program_name);
};

#endif