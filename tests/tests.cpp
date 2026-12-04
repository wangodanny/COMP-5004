//
// Created by Danny on 02/12/2026.
//

#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../include/tests.h"
#include "../include/CLIController.h"
#include "../include/FileService.h"
#include "../include/PopulationModel.h"
#include "../include/RecordStore.h"
#include "../include/Species.h"

namespace fs = std::filesystem;

namespace {
    bool approxEqual(double a, double b, double eps = 1e-6) {
        return std::fabs(a - b) < eps;
    }

    template <typename Func>
    bool throwsInvalidArgument(Func fn) {
        try {
            fn();
        } catch (const std::invalid_argument &) {
            return true;
        }
        return false;
    }
}

static void testSpecies_addRecord_happyPath() {
    // Auto-generated ID constructor marks record as modified
    Species s1("Nactus_serpensiula", "Night gecko", "Reptilia", "Endemic gecko", "VU",
               2026, 100.0, 2026, 0.1, 500.0);

    assert(s1.getSpeciesId() >= 1);
    assert(s1.getScientificName() == "Nactus_serpensiula");
    assert(s1.getCommonName() == "Night gecko");
    assert(s1.getTaxa() == "Reptilia");
    assert(s1.getDescription() == "Endemic gecko");
    assert(s1.getConservationStatus() == "VU");
    assert(s1.getAssessmentYear() == 2026);
    assert(approxEqual(s1.getInitialPop(), 100.0));
    assert(s1.getRecordedYear() == 2026);
    assert(approxEqual(s1.getInitialGrowthRate(), 0.1));
    assert(approxEqual(s1.getCarryCapacity(), 500.0));
    assert(s1.getIsModified() == true);
    s1.clearModifiedFlag();
    assert(s1.getIsModified() == false);
}

static void testSpecies_Operation_setIsModifiedFlag() {
    Species s1("Nactus_serpensiula", "Night gecko", "Reptilia", "Endemic gecko", "VU",
              2026, 100.0, 2026, 0.1, 500.0);

    // Actual updates should set isModified
    s1.updateDetails("Nactus_serpensiula", "Serpent Island gecko", "Reptilia", "Updated desc", "EN", 2026);
    assert(s1.getIsModified() == true);
    assert(s1.getCommonName() == "Serpent Island gecko");
    assert(s1.getConservationStatus() == "EN");
    s1.clearModifiedFlag();
    assert(s1.getIsModified() == false);
}

static void testSpecies_updateParameters() {
    Species s1("Nactus_serpensiula", "Night gecko", "Reptilia", "Endemic gecko", "VU",
              2026, 100.0, 2026, 0.1, 500.0);

    // Parameter order: (r, K, N0, recordedYear)
    s1.updateParameters(0.15, 600.0, 120.0, 2027);
    assert(s1.getIsModified() == true);
    assert(approxEqual(s1.getInitialGrowthRate(), 0.15));
    assert(approxEqual(s1.getCarryCapacity(), 600.0));
    assert(approxEqual(s1.getInitialPop(), 120.0));
    assert(s1.getRecordedYear() == 2027);
}

static void testSpecies_invalidData_failValidationCheck() {
    assert(throwsInvalidArgument([]() {
        Species bad("   ", "Common", "Taxa", "Desc", "LC", 2026, 10.0, 2026, 0.1, 100.0);
    }));
    assert(throwsInvalidArgument([]() {
        Species bad("Sci", "Common", "Taxa", "Desc", "LC", 0, 10.0, 2026, 0.1, 100.0);
    }));
    assert(throwsInvalidArgument([]() {
        Species bad("Sci", "Common", "Taxa", "Desc", "LC", 2026, 500.0, 2026, 0.1, 100.0);
    }));
    assert(throwsInvalidArgument([]() {
        Species bad(0, "Sci", "Common", "Taxa", "Desc", "LC", 2026, 10.0, 2026, 0.1, 100.0);
    }));
    assert(throwsInvalidArgument([]() {
        Species bad(std::numeric_limits<int>::max(), "Sci", "Common", "Taxa", "Desc", "LC", 2026, 10.0, 2026, 0.1, 100.0);
    }));

    std::cout << "[PASS] Species tests\n";

}


static void testPopulationModel_validateParameters() {
    assert(PopulationModel::validateParameters(100.0, 0.1, 500.0, 5) == true);
    assert(PopulationModel::validateParameters(100.0, 0.0, 100.0, 0) == true);

    assert(PopulationModel::validateParameters(0.0, 0.1, 500.0, 5) == false);
    assert(PopulationModel::validateParameters(100.0, -0.1, 500.0, 5) == false);
    assert(PopulationModel::validateParameters(600.0, 0.1, 500.0, 5) == false);
    assert(PopulationModel::validateParameters(100.0, 0.1, 500.0, -1) == false);
}

static void testPopulationModel_growthRateZero_noPopulationChange() {
    assert(approxEqual(PopulationModel::predict(100.0, 0.0, 500.0, 10), 100.0));
    assert(approxEqual(PopulationModel::predict(400.0, 0.0, 700.0, 10), 400.0));
}

static void testPopulationModel_elapsedYearsZero_noPopulationChange() {
    assert(approxEqual(PopulationModel::predict(100.0, 0.2, 500.0, 0), 100.0));
    assert(approxEqual(PopulationModel::predict(400.0, 0.2, 700.0, 0), 400.0));
}

static void testPopulationModel_logisticGrowthModel_happyPath() {
    // Standard logistic growth prediction:
    // N(10) = 500 / (1 + ((500 - 100) * exp(-0.1 * 10)) / 100) = 202.304838
    double predicted = PopulationModel::predict(100.0, 0.1, 500.0, 10);
    assert(approxEqual(predicted, 202.304838, 1e-5));
}

static void testPopulationModel_invalidData_throwError() {
    assert(throwsInvalidArgument([]() {
        PopulationModel::predict(100.0, -0.5, 500.0, 10);
    }));
    assert(throwsInvalidArgument([]() {
        PopulationModel::calculateRateFromObservations(100.0, 200.0, 2025, 2020);
    }));

    std::cout << "[PASS] PopulationModel tests\n";
}


static void testRecordStore_isEmpty() {
    const RecordStore store;
    assert(store.isEmpty() == true);
    assert(store.getRecordsSize() == 0);
}

static void testRecordStore_nullValue_notAdded() {
    RecordStore store;
    store.addRecord(nullptr);
    assert(store.getRecordsSize() == 0);
}

static void testRecordStore_addRecords() {
    RecordStore store;

    auto *s1 = new Species("Panthera_leo", "Lion", "Mammalia", "Savanna apex predator", "VU",
                           2026, 200.0, 2026, 0.05, 1000.0);
    auto *s2 = new Species("Panthera_tigris", "Tiger", "Mammalia", "Forest apex predator", "EN",
                           2026, 150.0, 2026, 0.04, 800.0);

    store.addRecord(s1);
    store.addRecord(s2);

    assert(store.isEmpty() == false);
    assert(store.getRecordsSize() == 2);
}

static void testRecordStore_searchByID() {
    RecordStore store;

    auto *s1 = new Species("Panthera_leo", "Lion", "Mammalia", "Savanna apex predator", "VU",
                           2026, 200.0, 2026, 0.05, 1000.0);
    auto *s2 = new Species("Panthera_tigris", "Tiger", "Mammalia", "Forest apex predator", "EN",
                           2026, 150.0, 2026, 0.04, 800.0);

    int id1 = s1->getSpeciesId();
    int id2 = s2->getSpeciesId();

    store.addRecord(s1);
    store.addRecord(s2);
    assert(store.searchByID(id1) == s1);
    assert(store.searchByID(id2) == s2);
    assert(store.searchByID(999999) == nullptr);
}

static void testRecordStore_searchByScientificName() {
    RecordStore store;

    auto *s1 = new Species("Panthera_leo", "Lion", "Mammalia", "Savanna apex predator", "VU",
                           2026, 200.0, 2026, 0.05, 1000.0);
    auto *s2 = new Species("Panthera_tigris", "Tiger", "Mammalia", "Forest apex predator", "EN",
                           2026, 150.0, 2026, 0.04, 800.0);


    store.addRecord(s1);
    store.addRecord(s2);
    assert(store.searchByScientificName("Panthera_tigris") == s2);
    assert(store.searchByScientificName("Unknown_species") == nullptr);
}

static void testRecordStore_searchByCommonName() {
    RecordStore store;

    auto *s1 = new Species("Panthera_leo", "Lion", "Mammalia", "Savanna apex predator", "VU",
                           2026, 200.0, 2026, 0.05, 1000.0);
    auto *s2 = new Species("Panthera_tigris", "Tiger", "Mammalia", "Forest apex predator", "EN",
                           2026, 150.0, 2026, 0.04, 800.0);

    store.addRecord(s1);
    store.addRecord(s2);
    assert(store.searchByCommonName("Lion") == s1);
    assert(store.searchByCommonName("Wolf") == nullptr);
}

static void testRecordStore_deteleRecord() {
    RecordStore store;

    auto *s1 = new Species("Panthera_leo", "Lion", "Mammalia", "Savanna apex predator", "VU",
                          2026, 200.0, 2026, 0.05, 1000.0);
    auto *s2 = new Species("Panthera_tigris", "Tiger", "Mammalia", "Forest apex predator", "EN",
                           2026, 150.0, 2026, 0.04, 800.0);

    const int id1 = s1->getSpeciesId();
    const int id2 = s2->getSpeciesId();

    store.addRecord(s1);
    store.addRecord(s2);

    assert(store.deleteRecord(id1) == true);
    assert(store.getRecordsSize() == 1);
    assert(store.deleteRecord(id2) == true);
    assert(store.getRecordsSize() == 0);
    assert(store.searchByID(id1) == nullptr);
    assert(store.deleteRecord(id1) == false);
}

static void testRecordStore_deleteAllRecords() {
    RecordStore store;

    auto *s1 = new Species("Panthera_leo", "Lion", "Mammalia", "Savanna apex predator", "VU",
                          2026, 200.0, 2026, 0.05, 1000.0);
    auto *s2 = new Species("Panthera_tigris", "Tiger", "Mammalia", "Forest apex predator", "EN",
                           2026, 150.0, 2026, 0.04, 800.0);

    store.deleteAllRecords();
    assert(store.getRecordsSize() == 0);


    std::cout << "[PASS] RecordStore tests\n";
}


static void testFileService_saveRecordToFile() {
    fs::create_directories("../data");

    const std::string fileA = "unit_test_species_a.csv";
    const std::string fileB = "unit_test_species_b.csv";
    const fs::path pathA = fs::path("../data") / fileA;
    const fs::path pathB = fs::path("../data") / fileB;

    fs::remove(pathA);
    fs::remove(pathB);

    {
        RecordStore store1;
        FileService fs1(&store1);

        auto *s1 = new Species("Chelonioidea", "Sea turtle", "Testudines",
                               "Cousin Island, Seychelles - Marine", "EN",
                               2026, 30.0, 1958, 0.02, 430.0);
        store1.addRecord(s1);

        assert(fs1.incrementalSave(fileA) == true);
        assert(fs::exists(pathA));
        assert(s1->getIsModified() == false);
    }

    {
        // Verify file can be read back again
        RecordStore store2;
        FileService fs2(&store2);

        assert(fs2.manualLoad(fileA) == true);
        assert(store2.getRecordsSize() == 1);

        Species *loaded = store2.searchByScientificName("Chelonioidea");
        assert(loaded != nullptr);
        assert(loaded->getCommonName() == "sea turtle");
        assert(loaded->getDescription() == "Cousin Island, Seychelles - Marine");
        assert(loaded->getConservationStatus() == "EN");
        assert(loaded->getRecordedYear() == 1958);
        assert(approxEqual(loaded->getInitialPop(), 30.0));
        assert(approxEqual(loaded->getCarryCapacity(), 430.0));
        assert(loaded->getIsModified() == false);

        // Exporting to a different file should write all records even when isModified == false
        assert(fs2.incrementalSave(fileB) == true);
        assert(fs::exists(pathB));
    }

    fs::remove(pathA);
    fs::remove(pathB);

    std::cout << "[PASS] FileService tests\n";
}

static void testCLIController() {
    RecordStore store;
    FileService fileService(&store);
    CLIController cli(&store, &fileService);

    // Feed scripted commands through redirected std::cin
    std::istringstream fakeInput(
        "add Nactus_serpensiula\n"
        "Night gecko\n"
        "Unknown\n"
        "Cousin Island\n"
        "EN\n"
        "2026\n"
        "121\n"
        "2025\n"
        "1\n"
        "2000\n"

        "update-params Nactus_serpensiula\n"

        "120\n"
        "2\n"
        "600\n"
        "2026\n"
        "quit\n"
    );
    std::ostringstream sinkOutput;

    auto *origCin = std::cin.rdbuf(fakeInput.rdbuf());
    auto *origCout = std::cout.rdbuf(sinkOutput.rdbuf());

    cli.run();

    std::cin.rdbuf(origCin);
    std::cout.rdbuf(origCout);

    assert(store.getRecordsSize() == 1);
    Species *added = store.searchByScientificName("Nactus_serpensiula");
    assert(added != nullptr);
    assert(added->getCommonName() == "Night gecko");
    assert(approxEqual(added->getInitialPop(), 120.0));
    assert(approxEqual(added->getInitialGrowthRate(), 2));
    assert(approxEqual(added->getCarryCapacity(), 600.0));

    std::cout << "[PASS] CLIController tests\n";
}

int main() {
    testSpecies_addRecord_happyPath();
    testSpecies_Operation_setIsModifiedFlag();
    testSpecies_invalidData_failValidationCheck();
    testSpecies_updateParameters();
    testPopulationModel_validateParameters();
    testPopulationModel_growthRateZero_noPopulationChange();
    testPopulationModel_elapsedYearsZero_noPopulationChange();
    testPopulationModel_logisticGrowthModel_happyPath();
    testPopulationModel_growthRateZero_noPopulationChange();
    testPopulationModel_invalidData_throwError();
    testRecordStore_isEmpty();
    testRecordStore_nullValue_notAdded();
    testRecordStore_addRecords();
    testRecordStore_searchByID();
    testRecordStore_searchByScientificName();
    testRecordStore_searchByCommonName();
    testFileService_saveRecordToFile();
    testRecordStore_deteleRecord();
    testRecordStore_deleteAllRecords();
    testCLIController();

    std::cout << "\nAll tests passed.\n";
    return 0;
}