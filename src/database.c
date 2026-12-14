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
int add_employee(Database *database, Employee employee)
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
    // logic:  checking the right pointer for the database and checking if we need to grow_storage in case of full database.
    database->employees[database->count] = employee;
    database->count++;

    return 1;
}

int grow_storage(Database *database)
{
    if (database == NULL) // checking if it's a null pointer, return 0 in that case
    {
        return 0;
    }

    int new_capacity = database->capacity * 2;

    Employee *new_employees = malloc(new_capacity * sizeof(Employee)); // returns 0 in case of failure , so nothing gets lost

    if (new_employees == NULL)
    {
        return 0;
    }

    for (int i = 0; i < database->count; i++) // this to copy filled slots
    {
        new_employees[i] = database->employees[i];
    }

    free(database->employees); // free the old array

    database->employees = new_employees;
    database->capacity = new_capacity;
    // updating the database

    return 1;
}
int get_count(const Database *database) // simple function to return the number of employees stored
{
    if (database == NULL)
    {
        return 0;
    }

    return database->count;
}

void free_database(Database *database) // ERASING MEMORY!
{
    if (database == NULL)
    {
        return;
    }

    free(database->employees); // free the allocated array
    free(database);            // free the structure itself
}
