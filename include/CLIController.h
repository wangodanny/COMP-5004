//
// Created by Danny on 29/11/2026.
//

#ifndef CODE_CLICONTROLLER_H
#define CODE_CLICONTROLLER_H

#include "RecordStore.h"
#include "FileService.h"
#include "PopulationModel.h"
#include <string>

/**
 * @class CLIController
 * @brief Manages the text-based hierarchical Command Line interface (CLI).
 *
 * Processes user commands, validates inputs and sends requests to the RecordStore, FileService and PopulationModel classes.
 */

class CLIController {
private:
    /**
     * @brief Define functions for the CLIController
     * @param store Create a new instance of RecordStore
     * @param fileSvc Create a new instance of FileService
     * @param isRunning Boolean flag to keep the program running as long as user does not enter the "quit" command
    */
    RecordStore *store;
    FileService *fileService;
    PopulationModel model;
    bool isRunning;

    // Menu & Help Output
    static void displayMainMenu();

    void displayHelp() const;

    // Command processor
    void processCommand(const std::string &inputLine);

    // CRUD & general Handlers
    void handleAddCommand(const std::string &args) const;

    void handleDeleteCommand(const std::string &args) const;

    void handleDeleteAllCommand() const;

    void handleSetParamsCommand(const std::string &args) const;

    // Search, Display & Sort Handlers
    void handleSearchCommand(const std::string &args) const;

    void handleDisplayCommand(const std::string &args) const;

    void handleSortCommand(const std::string &args);

    // Mathematical Prediction & File Handlers
    void handlePredictCommand(const std::string &args) const;

    void handleFileCommand(const std::string &command, const std::string &args) const;

    static int getValidatedInt(const std::string &prompt);

    static double getValidatedDouble(const std::string &prompt);

public:
    /**
     * @brief Construct a new CLIController with injected dependencies.
     * @param recordStore Pointer to the active RecordStore.
     * @param fileSvc Pointer to the active FileService.
    */
    CLIController(RecordStore *recordStore, FileService *fileSvc);

    ~CLIController() = default;

    /**
     * @brief Main execute loop that processes all commands until 'quit'.
     */
    void run();
};

#endif //CODE_CLICONTROLLER_H
