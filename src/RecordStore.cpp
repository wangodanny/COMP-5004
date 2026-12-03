//
// Created by Danny on 29/11/2026.
//

#include "../include/RecordStore.h"

#include <ranges>
#include <unordered_map>

// Destructor: Frees all dynamically allocated Species objects.
RecordStore::~RecordStore() {
    for (auto &pair: records) {
        delete pair.second;
    }
    records.clear();
}

// CRUD: Insert a new allocated Species keyed by its unique ID.
void RecordStore::addRecord(Species *newSpecies) {
    if (newSpecies == nullptr) return;

    int id = newSpecies->getSpeciesId();
    auto it = records.find(id);

    if (it != records.end()) {
        // Free the old pointer if overwriting an existing ID to prevent a memory leak.
        if (it->second != newSpecies) {
            delete it->second;
        }
        it->second = newSpecies;
    } else {
        records.emplace(id, newSpecies);
    }
}

// CRUD: Safely erase and delete a record by its unique ID.
bool RecordStore::deleteRecord(int targetID) {
    auto it = records.find(targetID);
    if (it == records.end()) {
        return false;
    }

    delete it->second;
    records.erase(it);
    return true;
}

bool RecordStore::deleteAllRecords() {
    if (records.empty()) {
        return true;
    }

    for (auto &pair: records) {
        delete pair.second;
    }
    records.clear();
    return true;
}

// Search by ID: O(1) average lookup using the hash map key.
Species *RecordStore::searchByID(int speciesID) const {
    auto it = records.find(speciesID);
    if (it != records.end()) {
        return it->second;
    }
    return nullptr;
}

// Search by Scientific Name: Linear scan over map values.
Species *RecordStore::searchByScientificName(const std::string &sciName) const {
    for (const auto &pair: records) {
        if (pair.second->getScientificName() == sciName) {
            return pair.second;
        }
    }
    return nullptr;
}

// Search by Common Name: Linear scan over map values.
Species *RecordStore::searchByCommonName(const std::string &comName) const {
    for (const auto &val: records | std::views::values) {
        if (val->getCommonName() == comName) {
            return val;
        }
    }
    return nullptr;
}
