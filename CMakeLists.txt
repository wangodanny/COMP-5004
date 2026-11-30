cmake_minimum_required(VERSION 4.3)
project(Code)

set(CMAKE_CXX_STANDARD 20)

add_executable(Code src/main.cpp
        src/CLIController.cpp
        include/CLIController.h
        src/RecordStore.cpp
        include/RecordStore.h
        src/FileService.cpp
        include/FileService.h
        src/Species.cpp
        include/Species.h
        include/Species.h
        src/PopulationModel.cpp
        include/PopulationModel.h)
