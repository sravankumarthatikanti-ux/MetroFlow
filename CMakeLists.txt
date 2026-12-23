cmake_minimum_required(VERSION 3.20)

project(MetroFlowDsaEngine
    VERSION 0.1.0
    DESCRIPTION "MetroFlow custom C++20 data-structures engine"
    LANGUAGES CXX
)

include(CTest)

option(METROFLOW_ENABLE_GTEST "Build GoogleTest suites when GoogleTest is already installed" ON)

add_subdirectory(engine)
