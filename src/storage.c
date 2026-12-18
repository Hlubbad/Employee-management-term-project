#include "../include/storage.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>

int save_database(const Database *database)
{
    if (database == NULL)
    {
        return 0;
    }

    // Open file for writing.
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL)
    {
        return 0;
    }

    // Write each employee in separate lines.
    for (int i = 0; i < database->count; i++)
    {
        Employee employee = database->employees[i];

        if (fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%d|%d|%d|%d|%d|%.2f|%s|%s\n",
                    employee.id,
                    employee.name.first,
                    employee.name.last,
                    employee.address.line,
                    employee.address.city,
                    employee.address.country,
                    employee.address.zip,
                    employee.hire_date.day,
                    employee.hire_date.month,
                    employee.hire_date.year,
                    employee.department,
                    employee.status,
                    employee.salary,
                    employee.email,
                    employee.phone) < 0)
        {
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0)
    {
        return 0;
    }

    return 1;
}

int load_database(Database *database)
{
    if (database == NULL)
    {
        return 0;
    }

    FILE *file = fopen(DATA_FILE, "r");

    // Start with an empty database if the file DNE.
    if (file == NULL)
    {
        if (errno == ENOENT)
        {
            return 1;
        }

        return 0;
    }

    char line[1024];

    // Read employees one by one.
    while (fgets(line, sizeof(line), file) != NULL)
    {
        Employee employee = {0};
        int department;
        int status;

        int fields = sscanf(line,
                            "%d|%31[^|]|%31[^|]|%63[^|]|%31[^|]|%31[^|]|%15[^|]|%d|%d|%d|%d|%d|%lf|%63[^|]|%19[^\r\n]",
                            &employee.id,
                            employee.name.first,
                            employee.name.last,
                            employee.address.line,
                            employee.address.city,
                            employee.address.country,
                            employee.address.zip,
                            &employee.hire_date.day,
                            &employee.hire_date.month,
                            &employee.hire_date.year,
                            &department,
                            &status,
                            &employee.salary,
                            employee.email,
                            employee.phone);

        // Check if all fields were read.
        if (fields != 15)
        {
            fclose(file);
            return 0;
        }

        if (department < HR || department > OPERATIONS ||
            status < ACTIVE || status > TERMINATED)
        {
            fclose(file);
            return 0;
        }

        employee.department = (enum Department)department;
        employee.status = (enum Status)status;

        // Add the employee to the database.
        if (add_employee(database, employee) == 0)
        {
            fclose(file);
            return 0;
        }
    }

    if (ferror(file))
    {
        fclose(file);
        return 0;
    }

    fclose(file);

    return 1;
}