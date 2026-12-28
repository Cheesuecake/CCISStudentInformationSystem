
#include <stdio.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "database.h"

#pragma comment(lib, "odbc32.lib")

static SQLHENV env = SQL_NULL_HENV;
static SQLHDBC dbc = SQL_NULL_HDBC;

// Display database errors
static void showSQLError(SQLSMALLINT type, SQLHANDLE handle)
{
    SQLCHAR state[6];
    SQLCHAR message[1024];
    SQLINTEGER error;
    SQLSMALLINT length;

    if (SQL_SUCCEEDED(SQLGetDiagRecA(
        type, handle, 1, state, &error,
        message, sizeof(message), &length)))
    {
        printf("\nSQL Error: %s\n", message);
    }
}

// 1. CONNECT DATABASE
int connectDatabase(void)
{
    SQLRETURN ret;

    SQLCHAR connectionString[] =
        "DRIVER={ODBC Driver 18 for SQL Server};"
        "SERVER=localhost;"
        "DATABASE=CCISStudentDB;"
        "Trusted_Connection=Yes;"
        "TrustServerCertificate=Yes;";

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_ENV, SQL_NULL_HANDLE, &env)))
        return 0;

    if (!SQL_SUCCEEDED(SQLSetEnvAttr(
        env, SQL_ATTR_ODBC_VERSION,
        (SQLPOINTER)SQL_OV_ODBC3, 0)))
        goto failed;

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_DBC, env, &dbc)))
        goto failed;

    ret = SQLDriverConnectA(
        dbc, NULL, connectionString,
        SQL_NTS, NULL, 0, NULL,
        SQL_DRIVER_NOPROMPT);

    if (SQL_SUCCEEDED(ret))
    {
        printf("Database connected successfully!\n");
        return 1;
    }

    showSQLError(SQL_HANDLE_DBC, dbc);

failed:
    printf("Database connection failed!\n");
    disconnectDatabase();
    return 0;
}

// 2. DISCONNECT DATABASE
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

// 3. INSERT STUDENT
int insertStudentDB(const Student* s)
{
    SQLHSTMT stmt = SQL_NULL_HSTMT;
    SQLRETURN ret;
    SQLLEN indicators[13];
    int i;

    const char* values[] = {
        s->studentID,
        s->firstName,
        s->middleName,
        s->lastName,
        s->suffix,
        s->program,
        NULL,
        s->section,
        s->webmail,
        s->contactNumber,
        s->academicYear,
        s->semester,
        s->enrollmentStatus
    };

    SQLULEN sizes[] = {
        25, 50, 50, 50, 10, 10, 0,
        10, 150, 20, 15, 20, 20
    };

    SQLCHAR query[] =
        "INSERT INTO dbo.Students "
        "(StudentID, FirstName, MiddleName, LastName, "
        "Suffix, Program, YearLevel, Section, Webmail, "
        "ContactNumber, AcademicYear, Semester, "
        "EnrollmentStatus) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)";

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_STMT, dbc, &stmt)))
        return 0;

    if (!SQL_SUCCEEDED(SQLPrepareA(
        stmt, query, SQL_NTS)))
        goto failed;

    for (i = 0; i < 13; i++)
    {
        if (i == 6)
        {
            indicators[i] = 0;

            ret = SQLBindParameter(
                stmt, i + 1, SQL_PARAM_INPUT,
                SQL_C_SLONG, SQL_INTEGER,
                0, 0, (SQLPOINTER)&s->yearLevel,
                0, &indicators[i]);
        }
        else
        {
            indicators[i] = SQL_NTS;

            ret = SQLBindParameter(
                stmt, i + 1, SQL_PARAM_INPUT,
                SQL_C_CHAR, SQL_VARCHAR,
                sizes[i], 0,
                (SQLPOINTER)values[i],
                sizes[i] + 1, &indicators[i]);
        }

        if (!SQL_SUCCEEDED(ret))
            goto failed;
    }

    if (!SQL_SUCCEEDED(SQLExecute(stmt)))
        goto failed;

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 1;

failed:
    showSQLError(SQL_HANDLE_STMT, stmt);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 0;
}

// 4. LOAD STUDENTS
int loadStudentsDB(void)
{
    SQLHSTMT stmt = SQL_NULL_HSTMT;
    SQLRETURN ret;
    SQLLEN indicators[13];

    Student s = { 0 };

    SQLCHAR query[] =
        "SELECT StudentID, FirstName, "
        "COALESCE(MiddleName, ''), LastName, "
        "COALESCE(Suffix, ''), Program, YearLevel, "
        "Section, Webmail, "
        "COALESCE(ContactNumber, ''), "
        "COALESCE(AcademicYear, ''), "
        "COALESCE(Semester, ''), "
        "COALESCE(EnrollmentStatus, '') "
        "FROM dbo.Students";

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_STMT, dbc, &stmt)))
        return 0;

    if (!SQL_SUCCEEDED(SQLExecDirectA(
        stmt, query, SQL_NTS)))
        goto failed;

#define BIND_TEXT(n, field) \
    if (!SQL_SUCCEEDED(SQLBindCol( \
        stmt, n, SQL_C_CHAR, s.field, \
        sizeof(s.field), &indicators[n - 1]))) \
        goto failed

    BIND_TEXT(1, studentID);
    BIND_TEXT(2, firstName);
    BIND_TEXT(3, middleName);
    BIND_TEXT(4, lastName);
    BIND_TEXT(5, suffix);
    BIND_TEXT(6, program);

    if (!SQL_SUCCEEDED(SQLBindCol(
        stmt, 7, SQL_C_SLONG,
        &s.yearLevel, sizeof(s.yearLevel),
        &indicators[6])))
        goto failed;

    BIND_TEXT(8, section);
    BIND_TEXT(9, webmail);
    BIND_TEXT(10, contactNumber);
    BIND_TEXT(11, academicYear);
    BIND_TEXT(12, semester);
    BIND_TEXT(13, enrollmentStatus);

#undef BIND_TEXT

    studentCount = 0;

    while ((ret = SQLFetch(stmt)) != SQL_NO_DATA)
    {
        if (ret != SQL_SUCCESS)
            goto failed;

        if (studentCount >= MAX_STUDENTS)
        {
            printf("Student capacity exceeded.\n");
            goto failed;
        }

        students[studentCount++] = s;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 1;

failed:
    showSQLError(SQL_HANDLE_STMT, stmt);
    studentCount = 0;
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    printf("Unable to load student records.\n");
    return 0;
}

// 5. UPDATE STUDENT
int updateStudentDB(const Student* s)
{
    SQLHSTMT stmt = SQL_NULL_HSTMT;
    SQLLEN indicators[13];
    SQLLEN affected;
    SQLRETURN ret;
    int i;

    SQLCHAR query[] =
        "UPDATE dbo.Students SET "
        "FirstName = ?, MiddleName = ?, "
        "LastName = ?, Suffix = ?, Program = ?, "
        "YearLevel = ?, Section = ?, Webmail = ?, "
        "ContactNumber = ?, AcademicYear = ?, "
        "Semester = ?, EnrollmentStatus = ? "
        "WHERE StudentID = ?";

    const char* values[] = {
        s->firstName,
        s->middleName,
        s->lastName,
        s->suffix,
        s->program,
        NULL,
        s->section,
        s->webmail,
        s->contactNumber,
        s->academicYear,
        s->semester,
        s->enrollmentStatus,
        s->studentID
    };

    SQLULEN sizes[] = {
        50, 50, 50, 10, 10, 0,
        10, 150, 20, 15, 20, 20, 25
    };

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_STMT, dbc, &stmt)))
        return 0;

    if (!SQL_SUCCEEDED(SQLPrepareA(
        stmt, query, SQL_NTS)))
        goto failed;

    for (i = 0; i < 13; i++)
    {
        if (i == 5)
        {
            indicators[i] = 0;

            ret = SQLBindParameter(
                stmt, i + 1, SQL_PARAM_INPUT,
                SQL_C_SLONG, SQL_INTEGER,
                0, 0, (SQLPOINTER)&s->yearLevel,
                0, &indicators[i]);
        }
        else
        {
            indicators[i] = SQL_NTS;

            ret = SQLBindParameter(
                stmt, i + 1, SQL_PARAM_INPUT,
                SQL_C_CHAR, SQL_VARCHAR,
                sizes[i], 0,
                (SQLPOINTER)values[i],
                sizes[i] + 1, &indicators[i]);
        }

        if (!SQL_SUCCEEDED(ret))
            goto failed;
    }

    if (!SQL_SUCCEEDED(SQLExecute(stmt)))
        goto failed;

    if (!SQL_SUCCEEDED(SQLRowCount(stmt, &affected))
        || affected != 1)
        goto failed;

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 1;

failed:
    showSQLError(SQL_HANDLE_STMT, stmt);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 0;
}

// 6. DELETE STUDENT
int deleteStudentDB(const char* studentID)
{
    SQLHSTMT stmt = SQL_NULL_HSTMT;
    SQLLEN indicator = SQL_NTS;
    SQLLEN affected;

    SQLCHAR query[] =
        "DELETE FROM dbo.Students "
        "WHERE StudentID = ?";

    if (!SQL_SUCCEEDED(SQLAllocHandle(
        SQL_HANDLE_STMT, dbc, &stmt)))
        return 0;

    if (!SQL_SUCCEEDED(SQLPrepareA(
        stmt, query, SQL_NTS)))
        goto failed;

    if (!SQL_SUCCEEDED(SQLBindParameter(
        stmt, 1, SQL_PARAM_INPUT,
        SQL_C_CHAR, SQL_VARCHAR,
        25, 0, (SQLPOINTER)studentID,
        26, &indicator)))
        goto failed;

    if (!SQL_SUCCEEDED(SQLExecute(stmt)))
        goto failed;

    if (!SQL_SUCCEEDED(SQLRowCount(stmt, &affected))
        || affected != 1)
        goto failed;

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 1;

failed:
    showSQLError(SQL_HANDLE_STMT, stmt);
    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return 0;
}
