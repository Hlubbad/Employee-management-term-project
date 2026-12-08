#ifndef DATABASE_H
#define DATABASE_H
#include "employee.h"

typedef struct Database Database;

struct Database
{
    Employee *employees;
    int count;
    int capacity;
};

Database *create_database(void);
int add_employee(Database *database, Employee employee);
int grow_storage(Database *database);
int get_count(const Database *database);
void free_database(Database *database);

#endif
