//
// Created by Danny on 30/11/2026.
//

#ifndef CODE_FILESERVICE_H
#define CODE_FILESERVICE_H

#include <string>
#include "RecordStore.h"

class FileService {
private:
/**
     * @brief Define functions for the FileService
     * @param store Create a new instance of RecordStore in memory
     * @param activeFilePath Save the current file path of an imported file 
     * in case user decides to save the imported records to another file
    */
    RecordStore *store;
    mutable std::string activeFilePath;

public:
    /**
     * @brief Construct a FileService linked to a specific RecordStore.
     */
    explicit FileService(RecordStore *store);

    ~FileService() = default;

    /**
     * @brief Automatically loads data from disk when the program starts.
     * @param filename Target database file (e.g. "species_db.txt")
     * @return Boolean true if file loaded successfully
     */
    bool autoLoad(const std::string &filename) const;

    /**
     * @brief Automatically saves when the program exists.
     * @param filename Target database file
     * @return true if save successful
     */
    bool autoSave(const std::string &filename) const;

    /**
     * @brief Loads a user-specific file mid-execution, overwriting existing records.
     * @param filename Target database file (e.g. "species_db.txt")
     * @return true if file was loaded successfully
     */
    bool manualLoad(const std::string &filename) const;

    /**
     * @brief Only saves records where isModified == true.
     * @param filename Target database file (e.g. "species_db.txt")
     * @return flag if the recorded was modified
     */
    bool incrementalSave(const std::string &filename) const;

    /**
     * @brief Deletes all records from the database file
     * @param filename Target database file (e.g. "species_db.txt")
     * @return true if file was cleaned successfully
     */
    bool deleteAllFromFile(const std::string &filename) const;

    /**
     * @brief Deletes the given record from the database file
     * @param filename Target database file (e.g. "species_db.txt")
     * @param targetID the ID to delete
     * @return true if record was deleted successfully
     */
    bool deleteFromFile(const std::string &filename, int targetID);

};


#endif //CODE_FILESERVICE_H
