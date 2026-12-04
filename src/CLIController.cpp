//
// Created by Danny on 29/11/2026.
//

#include "../include/CLIController.h"
#include <iostream>
#include <sstream>
#include <limits>

CLIController::CLIController(RecordStore *recordStore, FileService *fileSvc) : store(recordStore), fileService(fileSvc),
                                                                               isRunning(true) {
}

void CLIController::displayMainMenu() {
    std::cout << "\n ====== Species Database Menu ======\n";
    std::cout << "Commands:\n";
    std::cout << "   add <scientific_name>              - Add a new species record\n";
    std::cout << "   delete <id>                        - Delete a species record\n";
    std::cout << "   delete-all                         - Delete all records from the database\n";
    std::cout << "   update-params <scientific_name>    - Update a biological parameters for a species\n";
    std::cout << "   predict <scientific_name>          - Predict future population\n";
    std::cout << "   search <scientific_name>           - Find a specific record\n";
    std::cout << "   display all                        - Show all stored records\n";
    std::cout << "   display param                      - Show all stored parameters in records\n";
    std::cout << "   display status                     - Show all stored conservation status in records\n";
    std::cout << "   display taxonomy                   - Show all stored taxonomy in records\n";
    std::cout << "   save <filename>                    - Trigger incremental save\n";
    std::cout << "   load <filename>                    - Load records from file\n";
    std::cout << "   help                               - Get help on how to use the program\n";
    std::cout << "   quit                               - Exit and auto-save\n";
    std::cout << "=================================\n";
}

void CLIController::run() {
    std::string inputLine;
    displayMainMenu();

    while (isRunning) {
        std::cout << "\n> ";
        std::getline(std::cin, inputLine);

        if (inputLine.empty()) continue;
        processCommand(inputLine);
    }
}

void CLIController::processCommand(const std::string &inputLine) {
    std::stringstream ss(inputLine);
    std::string command;
    ss >> command;

    // Extract rest of the line after command as args
    std::string args;
    std::getline(ss, args);
    // Trim leading whitespace

    if (const size_t first = args.find_first_not_of(' '); first != std::string::npos) {
        args = args.substr(first);
    } else args = "";

    if (command == "quit") {
        isRunning = false;
    } else if (command == "add") {
        handleAddCommand(args);
    } else if (command == "delete") {
        handleDeleteCommand(args);
    }else if (command == "delete-all") {
        handleDeleteAllCommand();
    } else if (command == "update-params") {
        handleSetParamsCommand(args);
    } else if (command == "predict") {
        handlePredictCommand(args);
    } else if (command == "search") {
        handleSearchCommand(args);
    } else if (command == "display") {
        handleDisplayCommand(args);
    } else if (command == "save" || command == "load") {
        handleFileCommand(command, args);
    }else if (command == "help") {
        displayHelp();
    } else {
        std::cout << "Unknown command: " << command << ". Type 'quit' to exit.\n";
    }
}

void CLIController::displayHelp() const {
    std::cout << "\n";
    std::cout << "There are multiple commands you can run such as:\n";
    std::cout << "   add <scientific_name>       - Add a new species record\n";
    std::cout << "   delete <id>                 - Delete a species record\n";
    std::cout << "   delete-all                  - Delete all records from the database\n";
    std::cout << "   update-params <scientific_name> - Update a biological parameters for a species\n";
    std::cout << "   predict <scientific_name>   - Predict future population\n";
    std::cout << "   search <scientific_name>    - Find a specific record\n";
    std::cout << "   display all                 - Show all stored records\n";
    std::cout << "   display param               - Show all stored parameters in records\n";
    std::cout << "   display status              - Show all stored conservation status in records\n";
    std::cout << "   display taxonomy            - Show all stored taxonomy in records\n";
    std::cout << "   save <filename>             - Trigger incremental save\n";
    std::cout << "   load <filename>             - Load records from file\n";
    std::cout << "   quit                        - Exit and auto-save\n";
}


void CLIController::handleAddCommand(const std::string &args) const {
    if (args.empty()) {
        std::cout << "Error: You must provide a scientific name. (e.g. 'add Nactus_serpensiula)\n> ";
        return;
    }

    std::cout << "Enter a common name: ";
    std::string common;
    std::getline(std::cin, common);

    std::cout << "Enter the taxonomy: ";
    std::string tax;
    std::getline(std::cin, tax);

    std::cout << "Enter an description: ";
    std::string desc;
    std::getline(std::cin, desc);

    std::cout << "Enter conservation status ( Least Concern or LC, Near Threat or NT, Vulnerable or VU, Endangered or EN, Critically Endangered or CR): ";
    std::string consStatus;
    std::getline(std::cin, consStatus);

    std::cout << "Enter the year they were assessed: ";
    int assessYear;
    std::cin >> assessYear;

    std::cout << "Enter the initial population: ";
    int initialPopulation;
    std::cin >> initialPopulation;

    std::cout << "Enter the year that the population was recorded: ";
    int recordedPopYear;
    std::cin >> recordedPopYear;

    std::cout << "Enter the growth rate (must be greater than 0): ";
    int growthRate;
    std::cin >> growthRate;

    std::cout << "Enter the carry capacity (must be greater than 0): ";
    int carryCapacity;
    std::cin >> carryCapacity;

    try {
        auto *newSpecies = new Species(args, common, tax, desc, consStatus, assessYear, initialPopulation, recordedPopYear, growthRate, carryCapacity);
        store->addRecord(newSpecies);
        fileService->autoSave("species_db.txt");
        std::cout << "Successfully added with auto-generated ID: " << newSpecies->getSpeciesId() << "\n";
    } catch (const std::invalid_argument &e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void CLIController::handleDisplayCommand(const std::string &args) const {
    if (args == "all") {
        auto records = store->getRecords();
        if (records.empty()) {
            std::cout << "The database is empty.\n";
            return;
        }

        for (auto &pair: records) {
            if (pair.second != nullptr) {
                pair.second->displaySpecies();
            }
        }
    }

    if (args == "param") {
        auto records = store->getRecords();
        if (records.empty()) {
            std::cout << "The database is empty.\n";
            return;
        }
        for (auto &pair: records) {
            if (pair.second != nullptr) {
                pair.second->displayParameters();
            }
        }
    }

    if (args == "status") {
        auto records = store->getRecords();
        if (records.empty()) {
            std::cout << "The database is empty.\n";
            return;
        }
        for (auto &pair: records) {
            if (pair.second != nullptr) {
                pair.second->displayConservationStatus();
            }
        }
    }

    if (args == "taxonomy") {
        auto records = store->getRecords();
        if (records.empty()) {
            std::cout << "The database is empty.\n";
            return;
        }
        for (auto &pair: records) {
            if (pair.second != nullptr) {
                pair.second->displayTaxonomy();
            }
        }
    }
}

void CLIController::handlePredictCommand(const std::string &args) const {
    if (args.empty()) {
        std::cout << "Error: You must provide a scientific name or common name. (e.g. 'add Nactus_serpensiula)\n";
        return;
    }

    auto target = store->searchByScientificName(args);
    if (target == nullptr) {
        std::cout << "Error: The species '" << args << "' was not found.\n";
        return;
    }

    int years = getValidatedInt("Enter the number of years into the future to predict: ");

    Species *s = target;
    try {
        double prediction = model.predict(s->getInitialPop(), s->getInitialGrowthRate(), s->getCarryCapacity(), years);
        std::cout << "\n--- Population Prediction (" << model.getModelName() << ") ---\n";
        std::cout << "Species: " << s->getScientificName() << "\n";
        std::cout << "Initial Population (N0): " << s->getInitialPop() << " | r: " << s->getInitialGrowthRate() << " | K: " << s->getCarryCapacity() << "\n";
        std::cout << "Elapsed Years: " << years << "\n";
        std::cout << "Projected Population: " << prediction << "\n";
        std::cout << "--------------------------------------------------------\n";
    } catch (const std::invalid_argument &e) {
        std::cout << "Math Error: " << e.what() << "\n";
    }
}

void CLIController::handleSetParamsCommand(const std::string &args) const {
    if (args.empty()) {
        std::cout << "Error: You must provide a scientific name. (e.g. 'add Nactus_serpensiula)\n";
        return;
    }

    auto target = store->searchByScientificName(args);
    if (target == nullptr) {
        std::cout << "Error: The species '" << args << "' was not found.\n";
        return;
    }

    try {
        const double initialPop = getValidatedDouble("Enter new Initial Population (N0): ");
        const double initialGrowthRate = getValidatedDouble("Enter new Growth Rate (r): ");
        const double carryCapacity = getValidatedDouble("Enter new Carrying Capacity (K): ");
        const int newRecordedYear = getValidatedInt("Enter new recorded year: ");

        target->updateParameters(initialGrowthRate, carryCapacity, initialPop, newRecordedYear);
        fileService->autoSave("species_db.txt");

        std::cout << "Parameters updated.\n";
    } catch (const std::invalid_argument &e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    displayMainMenu();
}

void CLIController::handleDeleteCommand(const std::string &args) const {
    int targetID;
    try {
        targetID = std::stoi(args);
    } catch (...) {
        std::cout << "Error: Deletion requires a valid ID.\n";
        return;
    }

    if (store->deleteRecord(targetID) && fileService->deleteFromFile("species_db.txt", targetID)) {
        std::cout << "Species ID " << targetID << " safely deleted from memory and database.\n";
    } else {
        std::cout << "Sorry an error occurred.\n";
    }

    displayMainMenu();
}

void CLIController::handleDeleteAllCommand() const {
    if (store->deleteAllRecords() && fileService->deleteAllFromFile("species_db.txt")) {
        std::cout << "All records deleted.\n";
    } else {
        std::cout << "Error, please try again\n";
    }
}

void CLIController::handleSearchCommand(const std::string &args) const {
    auto targetScientific = store->searchByScientificName(args);
    auto targetCommon = store->searchByCommonName(args);
    if (targetScientific != nullptr) {
        targetScientific->displaySpecies();
    } else if (targetCommon != nullptr) {
        targetCommon->displaySpecies();
    } else {
        std::cout << "Error: The species '" << args << "' was not found.\n";
    }



}

void CLIController::handleFileCommand(const std::string &command, const std::string &args) const {
    if (args.empty()) {
        std::cout << "Error: Must provide a valid filename.\n";
        return;
    }

    if (command == "save") {
        fileService->incrementalSave(args);
    } else if (command == "load") {
        std::cout << "Warning: Loading mid-execution will append to current records. Proceed? (y/n): ";
        std::string confirm;
        std::getline(std::cin, confirm);
        if (confirm == "y" || confirm == "Y") {
            fileService->manualLoad(args);
        } else {
            std::cout << "Load cancelled.\n";
        }
    }
}

// ========
// Input Validation
// ========

int CLIController::getValidatedInt(const std::string &prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter an integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double CLIController::getValidatedDouble(const std::string &prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
