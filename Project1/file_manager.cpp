#include "file_manager.h"
#include "constants.h"
#include "input_utils.h"

#include <fstream>
#include <sstream>
#include <iostream>

// Разбиение строки из файла на отдельные поля по символу-разделителю
static std::vector<std::string> splitLineByDelimiter(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream stream(line);
    std::string part = EMPTY_STRING;
    while (std::getline(stream, part, delimiter)) {
        tokens.push_back(trimWhitespace(part));
    }
    return tokens;
}

bool isFileExisting(const std::string& fileName) {
    std::ifstream inputFile(fileName);
    return inputFile.good();
}

// Разбор одной строки файла учетных записей в структуру Account
static bool isAccountLineValid(const std::string& line, Account& account) {
    std::vector<std::string> parts = splitLineByDelimiter(line, FILE_DELIMITER);
    if (static_cast<int>(parts.size()) != ACCOUNT_FIELDS_COUNT) {
        return false;
    }
    if (!isIntegerNumeric(parts[FIELD_IDX_TWO]) || !isIntegerNumeric(parts[FIELD_IDX_THREE])) {
        return false;
    }
    account.login = parts[FIELD_IDX_ZERO];
    account.password = parts[FIELD_IDX_ONE];
    account.role = std::stoi(parts[FIELD_IDX_TWO]);
    account.status = std::stoi(parts[FIELD_IDX_THREE]);
    return isIntInRange(account.role, ROLE_USER, ROLE_ADMIN) &&
           isIntInRange(account.status, STATUS_PENDING, STATUS_BLOCKED);
}

void loadAccountsFromFile(const std::string& fileName, std::vector<Account>& accounts) {
    accounts.clear();
    if (!isFileExisting(fileName)) {
        return;
    }
    std::ifstream inputFile(fileName);
    std::string line = EMPTY_STRING;
    while (std::getline(inputFile, line)) {
        std::string cleaned = trimWhitespace(line);
        Account parsedAccount;
        if (!cleaned.empty() && isAccountLineValid(cleaned, parsedAccount)) {
            accounts.push_back(parsedAccount);
        }
    }
}

void saveAccountsToFile(const std::string& fileName, const std::vector<Account>& accounts) {
    std::ofstream outputFile(fileName);
    if (!outputFile.is_open()) {
        std::cout << ERR_FILE_WRITE_FAILED << fileName << NEWLINE_STR;
        return;
    }
    for (size_t i = ZERO_INDEX; i < accounts.size(); ++i) {
        outputFile << accounts[i].login << FILE_DELIMITER
                   << accounts[i].password << FILE_DELIMITER
                   << accounts[i].role << FILE_DELIMITER
                   << accounts[i].status << NEWLINE_STR;
    }
}

// Проверка и заполнение массивов зачетов и экзаменов студента из полей строки
static bool isStudentMarksParsed(const std::vector<std::string>& parts, Student& student) {
    for (int i = ZERO_INDEX; i < COUNT_OF_CREDITS; ++i) {
        std::string token = parts[STUDENT_CREDITS_START_IDX + i];
        if (!isIntegerNumeric(token)) {
            return false;
        }
        student.credits[i] = std::stoi(token);
        if (!isIntInRange(student.credits[i], CREDIT_FAILED, CREDIT_PASSED)) {
            return false;
        }
    }
    for (int j = ZERO_INDEX; j < COUNT_OF_EXAMS; ++j) {
        std::string token = parts[STUDENT_EXAMS_START_IDX + j];
        if (!isIntegerNumeric(token)) {
            return false;
        }
        student.examGrades[j] = std::stoi(token);
        if (!isIntInRange(student.examGrades[j], MIN_EXAM_GRADE, MAX_EXAM_GRADE)) {
            return false;
        }
    }
    return true;
}

// Разбор одной строки файла данных в структуру Student
static bool isStudentLineValid(const std::string& line, Student& student) {
    std::vector<std::string> parts = splitLineByDelimiter(line, FILE_DELIMITER);
    if (static_cast<int>(parts.size()) != STUDENT_TOTAL_FIELDS_COUNT) {
        return false;
    }
    if (!isIntegerNumeric(parts[FIELD_IDX_TWO]) || !isIntegerNumeric(parts[STUDENT_PUBLIC_IDX])) {
        return false;
    }
    student.groupNumber = parts[FIELD_IDX_ZERO];
    student.fullName = parts[FIELD_IDX_ONE];
    student.studyForm = std::stoi(parts[FIELD_IDX_TWO]);
    student.publicWork = std::stoi(parts[STUDENT_PUBLIC_IDX]);
    if (!isIntInRange(student.studyForm, STUDY_FORM_PAID, STUDY_FORM_BUDGET) ||
        !isIntInRange(student.publicWork, PUBLIC_WORK_NO, PUBLIC_WORK_YES)) {
        return false;
    }
    return isStudentMarksParsed(parts, student);
}

void loadStudentsFromFile(const std::string& fileName, std::vector<Student>& students) {
    students.clear();
    if (!isFileExisting(fileName)) {
        std::cout << ERR_FILE_STUDENTS_NOT_FOUND << NEWLINE_STR;
        return;
    }
    std::ifstream inputFile(fileName);
    std::string line = EMPTY_STRING;
    while (std::getline(inputFile, line)) {
        std::string cleaned = trimWhitespace(line);
        Student parsedStudent;
        if (!cleaned.empty() && isStudentLineValid(cleaned, parsedStudent)) {
            students.push_back(parsedStudent);
        }
    }
}

// Запись одной структуры Student в файловый поток
static void writeSingleStudentLine(std::ofstream& out, const Student& student) {
    out << student.groupNumber << FILE_DELIMITER
        << student.fullName << FILE_DELIMITER
        << student.studyForm;
    for (int i = ZERO_INDEX; i < COUNT_OF_CREDITS; ++i) {
        out << FILE_DELIMITER << student.credits[i];
    }
    for (int j = ZERO_INDEX; j < COUNT_OF_EXAMS; ++j) {
        out << FILE_DELIMITER << student.examGrades[j];
    }
    out << FILE_DELIMITER << student.publicWork << NEWLINE_STR;
}

void saveStudentsToFile(const std::string& fileName, const std::vector<Student>& students) {
    std::ofstream outputFile(fileName);
    if (!outputFile.is_open()) {
        std::cout << ERR_FILE_WRITE_FAILED << fileName << NEWLINE_STR;
        return;
    }
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        writeSingleStudentLine(outputFile, students[i]);
    }
}
