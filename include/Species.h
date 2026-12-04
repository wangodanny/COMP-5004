//
// Created by Danny on 30/11/2026.
//

#ifndef CODE_SPECIES_H
#define CODE_SPECIES_H

#include <string>


class Species {
private:
    /**
     * @brief Custom object that stores information about a particular animal
     */

    // Shared counter used for unique ID generation.
    inline static int idCounter = 1;

    /**
     * @brief Information about an animal.
     * 
     * @param scientificName Scientific name of an animal.
     * @param commonName Common name of an animal
     * @param taxa Taxonomy (Classification) of an animal.
     * @param description Brief description of the animal.
     * @param conservationStatus How endangered an animal is.
     * @param assessmentYear The year the animal was assessed for data. Defaults to the current year if none is given.
     */
    const int speciesId;
    std::string scientificName;
    std::string commonName;
    std::string taxa;

    // Conservation information
    std::string description;
    std::string conservationStatus;
    int assessmentYear;

    /**
     * @brief Population modelling parameters.
     * 
     * @param initialPop_N0 Initial population of a species
     * @param recordedYear Year the initial population was recorded
     * @param growthRate_r Rate the population grows per year
     * @param carryingCapacity_K The max population capacity of a group of species
     */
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
        double initialPop_N0,
        int recordedPopYear,
        double growthRate_r,
        double carryingCapacity_K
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
        double initialPopulation_N0,
        int recordPopYear,
        double intrinsicGrowthRate_r,
        double carryCapacity_K
    );

    // Prevent accidental duplication of species.
    Species(const Species &) = delete;

    Species &operator=(const Species &) = delete;

    /**
     * @brief Get the ID for a particular species
     * @return Return the ID for a particular species
     */
    int getSpeciesId() const;

    /**
     * @brief Get the scientific name for a particular species
     * @return Return the scientific name for a particular species
     */
    const std::string &getScientificName() const;

    /**
     * @brief Get the common name for a particular species
     * @return Return the common name for a particular species
     */
    const std::string &getCommonName() const;

    /**
     * @brief Get the taxonomy for a particular species
     * @return Return the taxonomy for a particular species
     */
    const std::string &getTaxa() const;

    /**
     * @brief Get the description for a particular species
     * @return Return the description for a particular species
     */
    const std::string &getDescription() const;

     /**
     * @brief Get the conservation status for a particular species
     * @return Return the conservation status for a particular species
     */
    const std::string &getConservationStatus() const;

    /**
     * @brief Get the assessment year for a particular species
     * @return Return the assessment year for a particular species
     */
    int getAssessmentYear() const;

    /**
     * @brief Get the initial population for a particular species
     * @return Return the initial population for a particular species as a double.
     */
    double getInitialPop() const;

    /**
     * @brief Get the initial population for a particular species
     * @return Return the initial population for a particular species as an integer.
     */
    int getRecordedYear() const;

    /**
     * @brief Get the initial growth rate for a particular species
     * @return Return the initial growth raten for a particular species as a double.
     */
    double getInitialGrowthRate() const;

    /**
     * @brief Get the carry capacity for a particular species
     * @return Return the carry capacity for a particular species as a double.
     */
    double getCarryCapacity() const;

    /**
     * @brief Check if a record has been modified
     * @return Boolean stating if a record has been modified
     */
    bool getIsModified() const;

    /**
     * @brief Clear the isModified flag once the record has been processed
     */
    void clearModifiedFlag();

    /**
     * @brief Update Species information
     * 
     * @param newSciName New scientific name of an animal.
     * @param newComName New common name of an animal
     * @param newTaxa New taxonomy (Classification) of an animal.
     * @param newDescription Updated brief description of the animal.
     * @param newStatus Updated status on how endangered an animal is.
     * @param newAssessmentYear Updated year the species was assessed for data. Defaults to the current year if none is given.
     */
    void updateDetails(
        std::string newSciName,
        std::string newComName,
        std::string newTaxa,
        std::string newDescription,
        std::string newStatus,
        int newAssessmentYear
    );

    /**
     * @brief Update population parameters.
     * 
     * @param newPopulation_N0 New population of a species.
     * @param newRecordedPopYear Updated year the population was recorded.
     * @param newGrowthRate_r Updated rate that the population grows per year.
     * @param newCarryCapacity_k The new max population capacity of a group of species.
     */
    void updateParameters(
        double newGrowthRate_r,
        double newCarryCapacity_k,
        double newPopulation_N0,
        int newRecordedPopYear
    );

    /**
     * @brief Output a particular species record to the console.
     */
    void displaySpecies() const;

    /**
     * @brief Output a particular species parameters to the console.
     */
    void displayParameters() const;

    /**
     * @brief Output a particular species conservation status to the console.
     */
    void displayConservationStatus() const;

    /**
     * @brief Output a particular species taxonomy to the console.
     */
    void displayTaxonomy() const;
};


#endif //CODE_SPECIES_H
