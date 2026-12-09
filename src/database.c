#include <stdio.h>
#include <stdlib.h>
#include "../include/database.h"

#define INITIAL_CAPACITY 5

// this function is going to return a pointer to a new database, or NULL in case of faliure
Database *create_database(void)
{
    Database *database = malloc(sizeof(Database));
    if (database == NULL)
    {
        return NULL;
    }
    database->count = 0;
    database->capacity = INITIAL_CAPACITY;

    database->employees = malloc(database->capacity * sizeof(Employee)); // this is the array that will hold the employees
    if (database->employees == NULL)                                     // checking second request, frees the first block if it fails
    {
        free(database);
        return NULL;
    }
    return database;
}
// add_employee function will return 1 if it succeed and 0 if it fails.
int add_emplpoyee(Database *database, Employee employee)
{
    if (database == NULL)
    {
        return 0;
    }

    if (database->count == database->capacity)
    {
        if (grow_storage(database) == 0)
        {
            return 0;
        }
    }
    // logic\ checking the right pointer for the database and checking if we need to grow_storage in case of full database.
    database->employees[database->count] = employee;
    database->count++;

    return 1;
}