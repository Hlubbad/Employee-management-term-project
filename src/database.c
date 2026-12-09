#include <stdio.h>
#include "../include/database.h"

#define INITIAL_CAPACITY 5

Database *create_database(void)
{
    Database *database = malloc(sizeof(Database));
    if (database == NULL)
    {
        return NULL;
    }
    database->count = 0;
    database->capacity = INITIAL_CAPACITY;

    database->employees = malloc(database->capacity * sizeof(Employee));
    if (database->employees == NULL)
    {
        free(database);
        return NULL;
    }
    return database;
}