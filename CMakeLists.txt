cmake_minimum_required(VERSION 4.3)
project(Code)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

set(CORE_SOURCES
        src/CLIController.cpp
        src/RecordStore.cpp
        src/FileService.cpp
        src/Species.cpp
        src/PopulationModel.cpp
)

# Main CLI application
add_executable(Code src/main.cpp ${CORE_SOURCES})

# Separate test target
add_executable(AllTests tests/tests.cpp ${CORE_SOURCES})
