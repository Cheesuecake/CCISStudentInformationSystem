IF DB_ID('CCISStudentDB') IS NULL
    CREATE DATABASE CCISStudentDB;
GO

USE CCISStudentDB;
GO

IF OBJECT_ID('dbo.Students', 'U') IS NULL
BEGIN
    CREATE TABLE Students (
        StudentID VARCHAR(25) PRIMARY KEY,
        FirstName NVARCHAR(50) NOT NULL,
        MiddleName NVARCHAR(50),
        LastName NVARCHAR(50) NOT NULL,
        Suffix NVARCHAR(10),
        Program VARCHAR(10) NOT NULL,
        YearLevel INT NOT NULL,
        Section VARCHAR(10) NOT NULL,
        Webmail VARCHAR(150) NOT NULL UNIQUE,
        ContactNumber VARCHAR(20),
        AcademicYear VARCHAR(15),
        Semester VARCHAR(20),
        EnrollmentStatus VARCHAR(20)
    );
END;
GO