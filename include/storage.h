#ifndef STORAGE_H
#define STORAGE_H

#include "database.h"

#define DATA_FILE "employees.txt"

// Saves the database to a file.
int save_database(const Database *database);

// Loads employees from the saved file.
int load_database(Database *database);

#endif