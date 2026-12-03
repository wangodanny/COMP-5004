//
// Created by Danny on 29/11/2026.
//

#ifndef CODE_RECORDSTORE_H
#define CODE_RECORDSTORE_H


#include <string>
#include <unordered_map>
#include "Species.h"

class RecordStore {
    /**
     * @brief Create a hash map to store Species objects with an unique ID <id, Species>.
     * @param int ID for the particular entry in the hash map.
     * @param Species Instance of the Species defined by the user.
     */
private:
    std::unordered_map<int, Species *> records;

public:
    RecordStore() = default;

    ~RecordStore();

    /**
     * @brief Add record to the record store.
     * @param newSpecies New species record, either added manually by the user or imported from a file.
     */
    void addRecord(Species *newSpecies);

    /**
     * @brief Delete record from the record store.
     * @param targetID ID of the record to be deleted.
     * @return Boolean true if the record was successfully deleted.
     */
    bool deleteRecord(int targetID);

    /**
    * @brief Delete all records from the record store.
    * @return Boolean true if all the records were successfully deleted.
    */
    bool deleteAllRecords();

    /**
     * @brief Search for and return a Species record using its ID.
     * @param targetID ID of the record.
     * @return Species record matching the requested ID.
     */
    Species *searchByID(int targetID) const;

    /**
     * @brief Search for and return a Species record using its scientific name.
     * @param sciName Scientific name of the record.
     * @return Species record matching the requested scientific name
     */
    Species *searchByScientificName(const std::string &sciName) const;

    /**
     * @brief Search for and return a Species record using its scientific name
     * @param sciName Scientific name of the record.
     * @return Species record matching the requested scientific name
     */
    Species *searchByCommonName(const std::string &comName) const;

    /**
     * @brief Return if the record store is empty or not.
     * @return Boolean representing whether the record store is empty or not.
     */
    bool isEmpty() const {
        return records.empty();
    }

    /**
     * @brief Return all records in the record store.
     * @return Hash map containing all records stored.
     */
    std::unordered_map<int, Species *> getRecords() const {
        return records;
    }

    /**
     * @brief Return how many entries are in the record store.
     * @return Integer of how many records are in the record store.
     */
    size_t getRecordsSize() const { return records.size(); }
};

#endif //CODE_RECORDSTORE_H
