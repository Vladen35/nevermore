#include "file_manager.h"
#include "constants.h"
#include "input_utils.h"

#include <fstream>
#include <iostream>
#include <sstream>

// Разбиение строки из файла на отдельные поля по символу-разделителю
static std::vector<std::string> splitLineByDelimiter(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream stream(line);
    std::string part;
    while (std::getline(stream, part, delimiter)) {
        tokens.push_back(trimWhitespace(part));
    }
    return tokens;
}

bool isFileExisting(const std::string& fileName) {
    std::ifstream inputFile(fileName);
    return inputFile.good();
}

// Разбор одной строки файла учетных записей в объект Account
static bool isAccountLineValid(const std::string& line, Account& account) {
    std::vector<std::string> parts = splitLineByDelimiter(line, FILE_DELIMITER);
    if (static_cast<int>(parts.size()) != ACCOUNT_FIELDS_COUNT) {
        return false;
    }
    int role = 0;
    int status = 0;
    if (!tryParseInt(parts[2], role) || !tryParseInt(parts[3], status)) {
        return false;
    }
    return account.setLogin(parts[0]) &&
           account.setPassword(parts[1]) &&
           account.setRole(role) &&
           account.setStatus(status);
}

std::vector<Account> loadAccountsFromFile(const std::string& fileName) {
    std::vector<Account> accounts;
    if (!isFileExisting(fileName)) {
        return accounts;
    }
    std::ifstream inputFile(fileName);
    std::string line;
    while (std::getline(inputFile, line)) {
        std::string cleaned = trimWhitespace(line);
        Account parsedAccount;
        if (!cleaned.empty() && isAccountLineValid(cleaned, parsedAccount)) {
            accounts.push_back(parsedAccount);
        }
    }
    return accounts;
}

void saveAccountsToFile(const std::string& fileName, const std::vector<Account>& accounts) {
    std::ofstream outputFile(fileName);
    if (!outputFile.is_open()) {
        std::cout << ERR_FILE_WRITE_FAILED << fileName << std::endl;
        return;
    }
    for (const auto& account : accounts) {
        outputFile << account.getLogin() << FILE_DELIMITER
                   << account.getPassword() << FILE_DELIMITER
                   << account.getRole() << FILE_DELIMITER
                   << account.getStatus() << std::endl;
    }
}

// Проверка и заполнение массивов зачетов и экзаменов студента из полей строки
static bool isStudentMarksParsed(const std::vector<std::string>& parts, Student& student) {
    for (int i = 0; i < COUNT_OF_CREDITS; ++i) {
        int credit = 0;
        if (!tryParseInt(parts[STUDENT_CREDITS_START_IDX + i], credit) ||
            !student.setCredit(i, credit)) {
            return false;
        }
    }
    for (int j = 0; j < COUNT_OF_EXAMS; ++j) {
        int grade = 0;
        if (!tryParseInt(parts[STUDENT_EXAMS_START_IDX + j], grade) ||
            !student.setExamGrade(j, grade)) {
            return false;
        }
    }
    return true;
}

// Разбор одной строки файла данных в объект Student
static bool isStudentLineValid(const std::string& line, Student& student) {
    std::vector<std::string> parts = splitLineByDelimiter(line, FILE_DELIMITER);
    if (static_cast<int>(parts.size()) != STUDENT_TOTAL_FIELDS_COUNT) {
        return false;
    }
    int studyForm = 0;
    int publicWork = 0;
    if (!tryParseInt(parts[2], studyForm) || !tryParseInt(parts[STUDENT_PUBLIC_IDX], publicWork)) {
        return false;
    }
    if (!student.setGroupNumber(parts[0]) ||
        !student.setFullName(parts[1]) ||
        !student.setStudyForm(studyForm) ||
        !student.setPublicWork(publicWork)) {
        return false;
    }
    return isStudentMarksParsed(parts, student);
}

std::vector<Student> loadStudentsFromFile(const std::string& fileName) {
    std::vector<Student> students;
    if (!isFileExisting(fileName)) {
        std::cout << ERR_FILE_STUDENTS_NOT_FOUND << std::endl;
        return students;
    }
    std::ifstream inputFile(fileName);
    std::string line;
    while (std::getline(inputFile, line)) {
        std::string cleaned = trimWhitespace(line);
        Student parsedStudent;
        if (!cleaned.empty() && isStudentLineValid(cleaned, parsedStudent)) {
            students.push_back(parsedStudent);
        }
    }
    return students;
}

// Запись одного объекта Student в файловый поток
static void writeSingleStudentLine(std::ofstream& out, const Student& student) {
    out << student.getGroupNumber() << FILE_DELIMITER
        << student.getFullName() << FILE_DELIMITER
        << student.getStudyForm();
    for (int i = 0; i < COUNT_OF_CREDITS; ++i) {
        out << FILE_DELIMITER << student.getCredit(i);
    }
    for (int j = 0; j < COUNT_OF_EXAMS; ++j) {
        out << FILE_DELIMITER << student.getExamGrade(j);
    }
    out << FILE_DELIMITER << student.getPublicWork() << std::endl;
}

void saveStudentsToFile(const std::string& fileName, const std::vector<Student>& students) {
    std::ofstream outputFile(fileName);
    if (!outputFile.is_open()) {
        std::cout << ERR_FILE_WRITE_FAILED << fileName << std::endl;
        return;
    }
    for (const auto& student : students) {
        writeSingleStudentLine(outputFile, student);
    }
}
