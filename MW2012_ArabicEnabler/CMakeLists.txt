cmake_minimum_required(VERSION 3.20)
project(MW2012_ArabicEnabler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(version SHARED
    src/version_proxy.cpp
    src/version.def
)

target_compile_definitions(version PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

set_target_properties(version PROPERTIES
    OUTPUT_NAME "version"
    PREFIX ""
)
