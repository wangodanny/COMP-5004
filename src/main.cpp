#include <iostream>

#include "../include/RecordStore.h"
#include "../include/FileService.h"
#include "../include/CLIController.h"

int main() {
    std::cout << "=========\n";
    std::cout << " Ecology and Population Dynamics\n";
    std::cout << "=========\n";

    // Initialise the unbounded memory manager (Linked List)
    RecordStore store;

    // Initialise the file service, passing it a pointer to the store
    FileService fileService(&store);

    // Auto-load data at startup
    std::cout << "Loading Database... \n";
    fileService.autoLoad("species_db.txt");

    // Initialise and run the User Interface
    CLIController cli(&store, &fileService);
    cli.run();

    // Auto-save data at exit
    std::cout << "\nSaving Database... \n";
    fileService.autoSave("species_db.txt");

    std::cout << "System shutting down. Goodbye!\n";
}
