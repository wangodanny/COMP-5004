//
// Created by Danny on 29/11/2026.
//

#ifndef CODE_RECORDSTORE_H
#define CODE_RECORDSTORE_H


#include <string>
#include <unordered_map>
#include "Species.h"

class RecordStore {
private:
    std::unordered_map<int, Species *> records;

public:
    RecordStore() = default;

    ~RecordStore();

    void addRecord(Species *newSpecies);

    bool deleteRecord(int targetID);

    // -----------------
    // Search Operations
    // -----------------

    // Search by unique species ID.
    Species *searchByID(int targetID) const;

    // Search by scientific name.
    Species *searchByScientificName(const std::string &sciName) const;

    // Search by common name.
    Species *searchByCommonName(const std::string &comName) const;

    // -----------------
    // Hashmap Information Operations
    // -----------------

    bool isEmpty() const {
        return records.empty();
    }

    std::unordered_map<int, Species *> getRecords() const {
        return records;
    }

    size_t getRecordsSize() const { return records.size(); }
};

#endif //CODE_RECORDSTORE_H
