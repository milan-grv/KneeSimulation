#ifndef CONFIG_PARSER_HPP
#define CONFIG_PARSER_HPP

#include <string>
#include <vector>
#include <memory>
#include "Bone.hpp"
#include "Ligament.hpp"

struct SceneData{
    std::vector<std::shared_ptr<Bone>> bones;
    std::vector<std::shared_ptr<Ligament>> ligaments;
};

class ConfigParser {
public:
    static SceneData loadScene(const std::string& filepath);
};

#endif