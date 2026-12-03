//
// Created by Danny on 30/11/2026.
//

#include "../include/FileService.h"
#include <unordered_map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <vector>
#include <string>

using namespace std;

FileService::FileService(RecordStore *recordStore) : store(recordStore) {
}

// Auto routines just wrap manual ones for easy calling from main.
bool FileService::autoLoad(const std::string &filename) const {
    return manualLoad(filename);
}

bool FileService::autoSave(const std::string &filename) const {
    return incrementalSave(filename);
}

bool FileService::manualLoad(const std::string &filename) const {
    const std::string path = "../data/" + filename;
    std::ifstream inFile(path, std::ios::binary);
    if (!inFile.is_open()) {
        std::cout << "Unable to open file '" << filename << "' (File may not exist yet).'.\n";
        return false;
    }

    // Read entire file and normalize \r\n and standalone \r into \n (needed for macOS)
    std::string content((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
    inFile.close();

    for (size_t i = 0; i < content.size(); ++i) {
        if (content[i] == '\r') {
            if (i + 1 < content.size() && content[i + 1] == '\n') {
                content.erase(i, 1);
            } else {
                content[i] = '\n';
            }
        }
    }

    int loadedCount = 0;
    int lineNum = 1;

    std::stringstream fileStream(content);
    std::string line;

    while (std::getline(fileStream, line)) {
        lineNum++;
        if (line.empty()) continue;

        try {
            std::stringstream ss(line);
            std::string token;
            std::vector<std::string> tokens;
            while (std::getline(ss, token, ',')) {
                tokens.push_back(token);
            }

            // Ignore trailing commas at the end of a CSV row
            while (!tokens.empty() && tokens.back().empty()) {
                tokens.pop_back();
            }

            // Skip header line if present
            if (lineNum == 1 && !tokens.empty() && tokens[0] == "ScientificName") {
                continue;
            }

            if (tokens.size() < 10) {
                std::cout << "Error on line " << lineNum << ": Expected at least 10 columns.\n";
                continue;
            }

            // Get strings separated by commas.
            const size_t n = tokens.size();
            const std::string &sciName = tokens[0];
            std::string &comName = tokens[1];
            std::transform(comName.begin(), comName.end(), comName.begin(), ::tolower);
            const std::string &taxa = tokens[2];

            // Rejoin any commas that appeared inside the description field
            std::string desc = tokens[3];
            for (size_t i = 4; i < n - 6; ++i) {
                desc += "," + tokens[i];
            }

            const std::string &consStatus = tokens[n - 6];
            int assessYear = std::stoi(tokens[n - 5]);
            double n0 = std::stod(tokens[n - 4]);
            int recYear = std::stoi(tokens[n - 3]);
            double r = std::stod(tokens[n - 2]);
            double K = std::stod(tokens[n - 1]);

            // allocate the Species payload and add it to the manager
            auto *loadedSpecies = new Species(sciName, comName, taxa, desc, consStatus, assessYear, n0, recYear, r, K);

            loadedSpecies->clearModifiedFlag();
            store->addRecord(loadedSpecies);
            loadedCount++;
        } catch (std::exception &e) {
            std::cout << "Error on line " << lineNum << ": " << e.what() << "\n";
        }
    }
    activeFilePath = path;
    inFile.close();
    std::cout << "Load Complete: " << loadedCount << " records loaded from '" << path << "'.\n";
    return true;
}

bool FileService::incrementalSave(const std::string &filename) const {
    // Open file in read/write mode (std::ios::in | std::ios::out).
    // Use std::ios::in as prevents file from being erased.
    const std::string path = "../data/" + filename;
    bool fileExists = std::filesystem::exists(path);
    bool isEmpty = !fileExists || std::filesystem::file_size(path) == 0;

    // Check if an existing non-empty file lacks a trailing newline
    bool needsLeadingNewline = false;
    if (!isEmpty) {
        std::ifstream checkFile(path, std::ios::binary);
        if (checkFile.is_open()) {
            checkFile.seekg(-1, std::ios::end);
            char lastChar = '\0';
            if (checkFile.get(lastChar) && lastChar != '\n' && lastChar != '\r') {
                needsLeadingNewline = true;
            }
        }
    }

    std::ofstream file(path, std::ios::app);
    if (!file.is_open()) {
        std::cout << "Unable to open file '" << path << "' for saving.\n";
        return false;
    }

    if (isEmpty) {
        file << "ScientificName,CommonName,Taxa,Description,ConStatus,AssessYear,N0,RecYear,r,K\n";
    } else if (needsLeadingNewline) {
        file << "\n";
    }
    // Set to the value in the hashmap

    const auto &records = store->getRecords();
    int modifiedCount = 0;

    //Check if we are writing to a different file than the one we imported.
    bool writeAll = isEmpty || (path != activeFilePath);

    for (auto &pair: records) {
        if (pair.second != nullptr) {
            auto i = pair.second;
            // Only triggers a write if the node was changed.
            if (writeAll || i->getIsModified()) {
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
