
#include <stdio.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "database.h"

#pragma comment(lib, "odbc32.lib")

static SQLHENV env = SQL_NULL_HENV;
static SQLHDBC dbc = SQL_NULL_HDBC;

int connectDatabase(void)
{
    SQLRETURN ret;

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env)))
        return 0;

    if (!SQL_SUCCEEDED(SQLSetEnvAttr(
        env, SQL_ATTR_ODBC_VERSION,
        (SQLPOINTER)SQL_OV_ODBC3, 0)))
    {
        disconnectDatabase();
        return 0;
    }

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_DBC, env, &dbc)))
    {
        disconnectDatabase();
        return 0;
    }

    SQLCHAR connectionString[] =
        "DRIVER={ODBC Driver 18 for SQL Server};"
        "SERVER=localhost;"
        "DATABASE=CCISStudentDB;"
        "Trusted_Connection=Yes;"
        "TrustServerCertificate=Yes;";

    ret = SQLDriverConnectA(
        dbc,
        NULL,
        connectionString,
        SQL_NTS,
        NULL,
        0,
        NULL,
        SQL_DRIVER_NOPROMPT
    );

    if (SQL_SUCCEEDED(ret))
    {
        printf("Database connected successfully!\n");
        return 1;
    }

    SQLCHAR state[6];
    SQLCHAR message[1024];
    SQLINTEGER error;
    SQLSMALLINT length;

    printf("Database connection failed!\n");

    if (SQL_SUCCEEDED(SQLGetDiagRecA(
        SQL_HANDLE_DBC, dbc, 1,
        state, &error, message,
        sizeof(message), &length)))
    {
        printf("Error: %s\n", message);
    }

    disconnectDatabase();
    return 0;
}

void disconnectDatabase(void)
{
    if (dbc != SQL_NULL_HDBC)
    {
        SQLDisconnect(dbc);
        SQLFreeHandle(SQL_HANDLE_DBC, dbc);
        dbc = SQL_NULL_HDBC;
    }

    if (env != SQL_NULL_HENV)
    {
        SQLFreeHandle(SQL_HANDLE_ENV, env);
        env = SQL_NULL_HENV;
    }
}
