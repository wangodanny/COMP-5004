//
// Created by Danny on 30/11/2026.
//

#include "../include/Species.h"
#include "../include/PopulationModel.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <limits>
#include <utility>

// ========
// Validation.
// ========

namespace {
    // Validate identification and conservation information.
    void validateDetails(
        const std::string &sciName,
        const std::string &comName,
        const std::string &taxa,
        const std::string &description,
        const std::string &status,
        int assessmentYear
    ) {
        if (sciName.find_first_not_of(" \t\r\n") == std::string::npos ||
            comName.find_first_not_of(" \t\r\n") == std::string::npos ||
            taxa.find_first_not_of(" \t\r\n") == std::string::npos ||
            description.find_first_not_of(" \t\r\n") == std::string::npos ||
            status.find_first_not_of(" \t\r\n") == std::string::npos) {
            throw std::invalid_argument("Species information cannot be empty");
        }

        if (assessmentYear <= 0) {
            throw std::invalid_argument("Assessment year must be positive.");
        }
    }

    // Validate population parameters before storing them.
    void validatePopulation(
        double n0,
        double r,
        double K,
        int recordedYear
    ) {
        if (!std::isfinite(n0) ||
            !std::isfinite(r) ||
            !std::isfinite(K) ||
            !PopulationModel::validateParameters(n0, r, K, 0)) {
            throw std::invalid_argument("Invalid population parameters.");
        }

        if (recordedYear <= 0) {
            throw std::invalid_argument("Recorded year must be positive.");
        }
    }
}


// ========
// Constructors.
// ========

// Creates a new Species using an automatic ID.
Species::Species(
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
) : Species(
    idCounter,
    std::move(sciName),
    std::move(comName),
    std::move(tax),
    std::move(desc),
    std::move(consStatus),
    assessYear,
    initialPop_N0,
    recordedPopYear,
    growthRate_r,
    carryingCapacity_K
) {
    // Newly created records are yet to be saved.
    isModified = true;
}

// Restores a species using its original saved ID.
Species::Species(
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
) : speciesId(savedId),
    scientificName(std::move(sciName)),
    commonName(std::move(comName)),
    taxa(std::move(tax)),
    description(std::move(desc)),
    conservationStatus(std::move(consStatus)),
    assessmentYear(assessYear),
    initialPop_N0(initialPopulation_N0),
    recordedYear(recordPopYear),
    growthRate_r(intrinsicGrowthRate_r),
    carryingCapacity_K(carryCapacity_K),
    isModified(false) {
    // Prevent invalid IDs and overflow.
    if (savedId <= 0 || savedId == std::numeric_limits<int>::max()) {
        throw std::invalid_argument("Invalid Species ID.");
    }

    validateDetails(
        scientificName,
        commonName,
        taxa,
        description,
        conservationStatus,
        assessmentYear
    );

    validatePopulation(
        initialPop_N0,
        growthRate_r,
        carryingCapacity_K,
        recordedYear
    );

    // Ensure future IDs don't clash with restored IDs.
    if (speciesId >= idCounter) {
        idCounter = speciesId + 1;
    }
}

// ========
// Identification getters.
// ========

int Species::getSpeciesId() const {
    return speciesId;
}

const std::string &Species::getScientificName() const {
    return scientificName;
}

const std::string &Species::getCommonName() const {
    return commonName;
}

const std::string &Species::getTaxa() const {
    return taxa;
}

// ========
// Conservation getters.
// ========

const std::string &Species::getDescription() const {
    return description;
}

const std::string &Species::getConservationStatus() const {
    return conservationStatus;
}

int Species::getAssessmentYear() const {
    return assessmentYear;
}

// ========
// Population Parameter getters.
// ========

double Species::getInitialPop() const {
    return initialPop_N0;
}

int Species::getRecordedYear() const {
    return recordedYear;
}

double Species::getInitialGrowthRate() const {
    return growthRate_r;
}

double Species::getCarryCapacity() const {
    return carryingCapacity_K;
}

// ========
// Incremental Saving helpers.
// ========

bool Species::getIsModified() const {
    return isModified;
}

void Species::clearModifiedFlag() {
    isModified = false;
}


// ========
// Species Information Update.
// ========

void Species::updateDetails(
    std::string newSciName,
    std::string newComName,
    std::string newTaxa,
    std::string newDescription,
    std::string newStatus,
    int newAssessmentYear
) {
    // validate all new information before changing the record.
    validateDetails(
        newSciName,
        newComName,
        newTaxa,
        newDescription,
        newStatus,
        newAssessmentYear
    );

    // Avoids marking unchanged records as modified
    if (scientificName == newSciName &&
        commonName == newComName &&
        taxa == newTaxa &&
        description == newDescription &&
        conservationStatus == newStatus &&
        assessmentYear == newAssessmentYear) {
        return;
    }

    scientificName = std::move(newSciName);
    commonName = std::move(newComName);
    taxa = std::move(newTaxa);
    description = std::move(newDescription);
    conservationStatus = std::move(newStatus);
    assessmentYear = newAssessmentYear;

    isModified = true;
}

void Species::updateParameters(
    const double newGrowthRate_r,
    const double newCarryCapacity_k,
    const double newPopulation_N0,
    const int newRecordedPopYear) {
    validatePopulation(
        newPopulation_N0,
        newGrowthRate_r,
        newCarryCapacity_k,
        newRecordedPopYear
    );

    // No changes needed if all values are identical.
    if (growthRate_r == newGrowthRate_r &&
        carryingCapacity_K == newCarryCapacity_k &&
        initialPop_N0 == newPopulation_N0 &&
        recordedYear == newRecordedPopYear) {
        return;
    }

    growthRate_r = newGrowthRate_r;
    carryingCapacity_K = newCarryCapacity_k;
    initialPop_N0 = newPopulation_N0;
    recordedYear = newRecordedPopYear;

    isModified = true;
}

// ========
// Display functions.
// ========

void Species::displaySpecies() const {
    std::cout << "\n----- Species Profile: ID "
            << speciesId << " -----\n";

    std::cout << "Scientific Name: " << scientificName << "\n";
    std::cout << "Common Name: " << commonName << "\n";
    std::cout << "Taxa: " << taxa << "\n";

    std::cout << "Description: " << description << "\n";
    std::cout << "Conservation Status: "
            << conservationStatus << "\n";
    std::cout << "Assessment Year: " << assessmentYear << "\n";

    std::cout << "Initial Population (N0): "
            << initialPop_N0 << "\n";
    std::cout << "Recorded Year: " << recordedYear << "\n";
    std::cout << "Growth Rate (r): " << growthRate_r << "\n";
    std::cout << "Carrying Capacity (K): "
            << carryingCapacity_K << "\n";

    std::cout << "--------------------------------------\n";
}

void Species::displayParameters() const {
    std::cout << "\n----- Population Parameters -----\n";

    std::cout << "Species ID: " << speciesId << "\n";
    std::cout << "Scientific Name: " << scientificName << "\n";
    std::cout << "Initial Population (N0): "
            << initialPop_N0 << "\n";
    std::cout << "Recorded Year: " << recordedYear << "\n";
    std::cout << "Growth Rate (r): " << growthRate_r << "\n";
    std::cout << "Carrying Capacity (K): "
            << carryingCapacity_K << "\n";

    std::cout << "---------------------------------\n";
}

void Species::displayConservationStatus() const {
    std::cout << "\n----- Conservation Information -----\n";

    std::cout << "Species ID: " << speciesId << "\n";
    std::cout << "Scientific Name: " << scientificName << "\n";
    std::cout << "Status: " << conservationStatus << "\n";
    std::cout << "Assessment Year: " << assessmentYear << "\n";

    std::cout << "------------------------------------\n";
}

void Species::displayTaxonomy() const {
    std::cout << "\n----- Species Identification -----\n";

    std::cout << "Species ID: " << speciesId << "\n";
    std::cout << "Scientific Name: " << scientificName << "\n";
    std::cout << "Common Name: " << commonName << "\n";
    std::cout << "Taxa: " << taxa << "\n";

    std::cout << "----------------------------------\n";
}
