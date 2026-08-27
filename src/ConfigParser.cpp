#include "ConfigParser.hpp"
#include <fstream>
#include <stdexcept>
#include <unordered_map>
#include <cstdio>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

Eigen::Vector3d parseVector3d(const json& j_vec) {
    return Eigen::Vector3d(j_vec[0], j_vec[1], j_vec[2]);
}

Eigen::Matrix3d parseMatrix3d(const json& j_mat) {
    Eigen::Matrix3d m;
    m << j_mat[0][0], j_mat[0][1], j_mat[0][2],
         j_mat[1][0], j_mat[1][1], j_mat[1][2],
         j_mat[2][0], j_mat[2][1], j_mat[2][2];
    return m;
}

std::shared_ptr<Bone> parseBone(const json& b_json) {
    std::string name = b_json["name"];
    double mass = b_json["mass"];
    
    Eigen::Vector3d com = parseVector3d(b_json["center_of_mass"]);
    Eigen::Matrix3d inertia = parseMatrix3d(b_json["inertia_tensor"]);
    
    auto bone = std::make_shared<Bone>(name, mass, com, inertia);

    if (b_json.contains("position")) {
        bone->setPosition(parseVector3d(b_json["position"]));
    }

    if (b_json.contains("insertion_points")) {
        for (auto& el : b_json["insertion_points"].items()) {
            bone->addInsertionPoint(el.key(), parseVector3d(el.value()));
        }
    }

    return bone;
}

std::shared_ptr<Ligament> parseLigament(
    const json& l_json, 
    const std::unordered_map<std::string, std::shared_ptr<Bone>>& bone_map) 
{
    std::string name = l_json["name"];
    std::string boneA_name = l_json["bone_A"];
    std::string siteA = l_json["site_A"];
    std::string boneB_name = l_json["bone_B"];
    std::string siteB = l_json["site_B"];

    double rest_length = l_json["rest_length"];
    double stiffness = l_json["stiffness"];
    double damping = l_json["damping"];

    auto itA = bone_map.find(boneA_name);
    auto itB = bone_map.find(boneB_name);

    if (itA == bone_map.end() || itB == bone_map.end()) {
        char err_msg[256];
        snprintf(err_msg, sizeof(err_msg), "Ligament '%s' references an unknown bone.", name.c_str());
        throw std::runtime_error(err_msg);
    }

    return std::make_shared<Ligament>(
        name,
        itA->second, siteA,
        itB->second, siteB,
        rest_length, stiffness, damping
    );
}

SceneData ConfigParser::loadScene(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Can not open file.");
    }

    json j;
    try {
        file >> j;
    } catch (const json::parse_error& e) {
        throw std::runtime_error("JSON file parsing error.");
    }

    SceneData scene;
    std::unordered_map<std::string, std::shared_ptr<Bone>> bone_map;

    if (j.contains("bones") && j["bones"].is_array()) {
        for (const auto& b_json : j["bones"]) {
            auto bone = parseBone(b_json);
            scene.bones.push_back(bone);
            bone_map[bone->getName()] = bone;
        }
    }

    if (j.contains("ligaments") && j["ligaments"].is_array()) {
        for (const auto& l_json : j["ligaments"]) {
            auto ligament = parseLigament(l_json, bone_map);
            scene.ligaments.push_back(ligament);
        }
    }

    return scene;
}