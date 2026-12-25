cmake_minimum_required(VERSION 3.22)

# All the preamps in one build. Each folder also builds by itself.
project(UmberfieldPreamps VERSION 0.1.0 LANGUAGES C CXX)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.12
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

enable_testing()
file(STRINGS installer/products.txt products REGEX "^[^#]")
foreach(line IN LISTS products)
    string(REPLACE "|" ";" line "${line}")
    list(GET line 3 folder)
    add_subdirectory(${folder})
endforeach()
