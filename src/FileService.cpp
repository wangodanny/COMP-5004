//
// Created by Danny on 30/11/2026.
//

#include "../include/FileService.h"
#include <unordered_map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

FileService::FileService(RecordStore *recordStore) : store(recordStore) {
}

// Auto routines just warp manual ones for easy calling from main.
bool FileService::autoLoad(const std::string &filename) const {
    return manualLoad(filename);
}

bool FileService::autoSave(const std::string &filename) const {
    return incrementalSave(filename);
}

bool FileService::manualLoad(const std::string &filename) const {
    std::ifstream inFile("../data/" + filename);
    if (!inFile.is_open()) {
        std::cout << "Unable to open file '" << filename << "' (File may not exist yet). (Working dir: " << std::filesystem::current_path().string() << "').\n";
        return false;
    }

    std::string line;
    std::getline(inFile, line); // Skip Header line.

    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;

        std::string sciName, comName, taxa, desc, consStatus;
        int assessYear, recYear;
        double n0, r, K;

        // Get strings separated by commas.
        std::getline(ss, sciName, ',');
        std::getline(ss, comName, ',');
        std::getline(ss, taxa, ',');
        std::getline(ss, desc, ',');
        std::getline(ss, consStatus, ',');

        // Get Nums separated by commas.
        std::getline(ss, token, ',');
        assessYear = std::stoi(token);
        std::getline(ss, token, ',');
        n0 = std::stod(token);
        std::getline(ss, token, ',');
        recYear = std::stoi(token);
        std::getline(ss, token, ',');
        r = std::stod(token);
        std::getline(ss, token, ',');
        K = std::stod(token);

        // allocate the Species payload and add it to the manager
        auto *loadedSpecies = new Species(sciName, comName, taxa, desc, consStatus, assessYear, n0, recYear, r, K);

        loadedSpecies->clearModifiedFlag();
        store->addRecord(loadedSpecies);
    }
    inFile.close();
    return true;
}

bool FileService::incrementalSave(const std::string &filename) const {
    // Open file in read/write mode (std::ios::in | std::ios::out).
    // Use std::ios::in as prevents file from being erased.
    std::fstream file(filename, std::ios::in | std::ios::out);

    // If the file doesn't exist create it.
    if (!file.is_open()) {
        file.open(filename, std::ios::out);
        if (!file.is_open()) return false;

        // Create a CSV header.
        file << "ScientificName,CommonName,Taxa,Description,ConStatus,AssessYear,N0,RecYear,r,K\n";
    }

    const auto records = store->getRecords();
    int modifiedCount = 0;

    // Set to the value in the hashmap

    for (auto &pair: records) {
        if (pair.second != nullptr) {
            auto i = pair.second;
            // Only triggers a write if the node was changed.
            if (i->getIsModified()) {
                file.seekp(0, std::ios::end);
                file << i->getScientificName() << ","
                        << i->getCommonName() << ","
                        << i->getTaxa() << ","
                        << i->getDescription() << ","
                        << i->getConservationStatus() << ","
                        << i->getAssessmentYear() << ","
                        << i->getInitialPop() << ","
                        << i->getRecordedYear() << ","
                        << i->getInitialGrowthRate() << ","
                        << i->getCarryCapacity() << "\n";

                i->clearModifiedFlag();
                modifiedCount++;
            }
        }
    }

    file.close();
    std::cout << "Save Complete: " << modifiedCount << " records updated in file.\n";
    return true;
}
