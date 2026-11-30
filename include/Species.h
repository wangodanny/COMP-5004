//
// Created by Danny on 30/11/2026.
//

#ifndef CODE_SPECIES_H
#define CODE_SPECIES_H

#include <string>


class Species {
private:
    // Shared counter used for unique ID generation.
    inline static int idCounter = 1;

    // Species identification.
    const int speciesId;
    std::string scientificName;
    std::string commonName;
    std::string taxa;

    // Conservation information
    std::string description;
    std::string conservationStatus;
    int assessmentYear;

    // Population modelling parameters.
    double initialPop_N0;
    int recordedYear;
    double growthRate_r;
    double carryingCapacity_K;

    // Tracks any unsaved changes made to that ID.
    bool isModified;

public:
    // Constructor for creating a new Species.
    Species(
        std::string sciName,
        std::string comName,
        std::string tax,
        std::string desc,
        std::string consStatus,
        int assessYear,
        double n0,
        int recYear,
        double r,
        double K
    );

    // Constructor for restoring an existing species from a file.
    Species(
        int savedId,
        std::string sciName,
        std::string comName,
        std::string tax,
        std::string desc,
        std::string consStatus,
        int assessYear,
        double n0,
        int recYear,
        double r,
        double K
    );

    // Prevent accidental duplication of species.
    Species(const Species &) = delete;

    Species &operator=(const Species &) = delete;

    // Identification getters.
    int getSpeciesId() const;

    const std::string &getScientificName() const;

    const std::string &getCommonName() const;

    const std::string &getTaxa() const;

    // Conservation getters.
    const std::string &getDescription() const;

    const std::string &getConservationStatus() const;

    int getAssessmentYear() const;

    // Population parameter getters.
    double getInitialPop() const;

    int getRecordedYear() const;

    double getInitialGrowthRate() const;

    double getCarryCapacity() const;

    //Incremental Persistence Helpers.
    bool getIsModified() const;

    void clearModifiedFlag();

    // Update Species information
    void updateDetails(
        std::string newSciName,
        std::string newComName,
        std::string newTaxa,
        std::string newDescription,
        std::string newStatus,
        int newAssessmentYear
    );

    // Update population parameters.
    void updateParameters(
        double newGrowthRate_r,
        double newCarryCapcity_k,
        double newPopulation_N0,
        int newRecordedYear
    );

    // Display operations.
    void displaySpecies() const;

    void displayParameters() const;

    void displayConservationStatus() const;

    void displayTaxonomy() const;
};


#endif //CODE_SPECIES_H
