
#include <stdio.h>
#include "database.h"

int main(void)
{
    printf("====================================\n");
    printf(" PUP CCIS STUDENT INFORMATION SYSTEM\n");
    printf("====================================\n\n");

    if (!connectDatabase())
    {
        printf("Unable to start the system.\n");
        return 1;
    }

    printf("System is ready!\n");

    disconnectDatabase();

    return 0;
}
