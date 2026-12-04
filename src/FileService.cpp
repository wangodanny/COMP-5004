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
    return incrementalSave(activeFilePath.empty() ? filename : "");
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
    int lineNum = 0;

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
            if (lineNum == 1 && !tokens.empty() && tokens[0] == "ID") {
                continue;
            }

            if (tokens.size() < 10) {
                std::cout << "Error on line " << lineNum << ": Expected at least 10 columns.\n";
                continue;
            }

            // Get strings separated by commas.
            const size_t n = tokens.size();
            int id = std::stoi(tokens[0]);
            const std::string &sciName = tokens[1];
            std::string &comName = tokens[2];
            std::transform(comName.begin(), comName.end(), comName.begin(), ::tolower);
            const std::string &taxa = tokens[3];

            // Rejoin any commas that appeared inside the description field
            std::string desc = tokens[4];
            for (size_t i = 5; i < n - 6; ++i) {
                desc += "," + tokens[i];
            }

            const std::string &consStatus = tokens[n - 6];
            int assessYear = std::stoi(tokens[n - 5]);
            double n0 = std::stod(tokens[n - 4]);
            int recYear = std::stoi(tokens[n - 3]);
            double r = std::stod(tokens[n - 2]);
            double K = std::stod(tokens[n - 1]);

            // allocate the Species payload and add it to the manager
            auto *loadedSpecies = new Species(id,sciName, comName, taxa, desc, consStatus, assessYear, n0, recYear, r, K);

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
    const std::string path = filename.empty() ? activeFilePath : ("../data/" + filename);

    if (path.empty() || std::filesystem::is_directory(path)) {
        std::cout << "Error: No active file specified for saving.\n";
        return false;
    }

    const bool isEmpty = !std::filesystem::exists(path) || std::filesystem::file_size(path) == 0;

    // 1. Load existing lines before truncating the file
    std::vector<std::string> lines;
    if (!isEmpty) {
        std::ifstream inFile(path);
        std::string line;
        while (std::getline(inFile, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) lines.push_back(line);
        }
    }

    if (lines.empty()) {
        lines.push_back("ID,ScientificName,CommonName,Taxa,Description,ConStatus,AssessYear,N0,RecYear,r,K");
    }


    // Set to the value in the hashmap

    const auto &records = store->getRecords();
    int modifiedCount = 0;

    //Check if we are writing to a different file than the one we imported.
    bool writeAll = path.empty() || path != activeFilePath;

    for (auto &pair: records) {
        if (pair.second != nullptr) {
            auto i = pair.second;
            // Only triggers a write if the node was changed.
            if (writeAll || i->getIsModified()) {
                const std::string idPrefix = std::to_string(i->getSpeciesId()) + ",";
                std::ostringstream files;
               files << i->getSpeciesId() << ","
                        << i->getScientificName() << ","
                        << i->getCommonName() << ","
                        << i->getTaxa() << ","
                        << i->getDescription() << ","
                        << i->getConservationStatus() << ","
                        << i->getAssessmentYear() << ","
                        << i->getInitialPop() << ","
                        << i->getRecordedYear() << ","
                        << i->getInitialGrowthRate() << ","
                        << i->getCarryCapacity();

                        bool replaced = false;
                        for (std::string &existingLine : lines) {
                            if (existingLine.starts_with(idPrefix)) {
                                existingLine = files.str();
                                replaced = true;
                                break;
                            }
                        }

                        if (!replaced) {
                            lines.push_back(files.str());
                        }

                        i->clearModifiedFlag();
                        modifiedCount++;
            }
        }
    }

    // 3. Truncate and write all updated lines to the database file
    std::ofstream file(path, std::ios::trunc);
    if (!file.is_open()) {
        std::cout << "Unable to open file '" << path << "' for saving.\n";
        return false;
    }

    for (const std::string &outLine : lines) {
        file << outLine << "\n";
    }

    activeFilePath = path;
    file.close();
    std::cout << "Save Complete: " << modifiedCount << " records updated in file.\n";
    return true;
}

bool FileService::deleteAllFromFile(const std::string &filename) const {
    const std::string path = filename.empty() ? activeFilePath : ("../data/" + filename);

    if (path.empty() || std::filesystem::is_directory(path)) {
        std::cout << "Error: No active file specified for deleting.\n";
        return false;
    }

    std::ofstream file(path, std::ios::trunc);
    file.close();
    return true;
}

bool FileService::deleteFromFile(const std::string &filename, int targetID) {
        const std::string path = filename.empty() ? activeFilePath : ("../data/" + filename);
        if (path.empty() || std::filesystem::is_directory(path) || !std::filesystem::exists(path)) {
            return true;
        }

        std::ifstream inFile(path);
        if (!inFile.is_open()) {
            std::cout << "Unable to open file '" << path << "'.\n";
            return false;
        }

        // Normalize \r\n and standalone \r into \n (needed for macOS)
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

        const std::string idPrefix = std::to_string(targetID) + ",";
        std::stringstream fileStream(content);
        std::vector<std::string> keptLines;
        std::string line;
        while (std::getline(fileStream, line)) {
            if (!line.empty() && line.rfind(idPrefix, 0) != 0) {
                keptLines.push_back(line);
            }
        }
        inFile.close();

        std::ofstream outFile(path, std::ios::trunc);
        if (!outFile.is_open()) {
            std::cout << "Unable to open file '" << path << "' for writing.\n";
            return false;
        }
        for (const std::string &keptLine : keptLines) {
            outFile << keptLine << "\n";
        }
        return true;
}
