cmake_minimum_required(VERSION 3.16)
project(KneeSimulation VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")

include_directories(include)

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include(FetchContent)
FetchContent_Declare(
	json
	URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

FetchContent_Declare(
	eigen
	URL https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.tar.gz
)
FetchContent_MakeAvailable(eigen)

add_executable(KneeSimulation
				src/main.cpp
				src/Bone.cpp
				src/Ligament.cpp
				src/ConfigParser.cpp
				src/Integrator.cpp 
				src/SimulationEngine.cpp 
				src/AppConfig.cpp 
				src/DataExporter.cpp
				src/SimulationController.cpp)
				
target_link_libraries(KneeSimulation PRIVATE nlohmann_json::nlohmann_json Eigen3::Eigen)