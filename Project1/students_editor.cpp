#include "students_editor.h"
#include "constants.h"
#include "input_utils.h"
#include "file_manager.h"

#include <iostream>

bool isAllCreditsPassed(const Student& student) {
    for (int i = 0; i < COUNT_OF_CREDITS; ++i) {
        if (student.getCredit(i) != CREDIT_PASSED) {
            return false;
        }
    }
    return true;
}

bool isStudentExcellent(const Student& student) {
    for (int i = 0; i < COUNT_OF_EXAMS; ++i) {
        if (student.getExamGrade(i) < EXCELLENT_MIN_GRADE) {
            return false;
        }
    }
    return true;
}

std::string formatCreditsList(const Student& student) {
    std::string text;
    for (int i = 0; i < COUNT_OF_CREDITS; ++i) {
        if (i > 0) {
            text += " ";
        }
        text += (student.getCredit(i) == CREDIT_PASSED) ? TEXT_CREDIT_PASS : TEXT_CREDIT_FAIL;
    }
    return text;
}

std::string formatExamsList(const Student& student) {
    std::string text;
    for (int i = 0; i < COUNT_OF_EXAMS; ++i) {
        if (i > 0) {
            text += " ";
        }
        text += std::to_string(student.getExamGrade(i));
    }
    return text;
}

// Печать одной строки с данными студента в общей таблице
static void printSingleStudentRow(const Student& student, int rowNumber) {
    std::string pubStr = (student.getPublicWork() == PUBLIC_WORK_YES) ? TEXT_PUBLIC_YES : TEXT_PUBLIC_NO;
    double avgGrade = student.calculateAverageGrade();
    std::cout << "| " << formatTableCell(std::to_string(rowNumber), WIDTH_NUM)
              << " | " << formatTableCell(student.getGroupNumber(), WIDTH_GROUP)
              << " | " << formatTableCell(student.getFullName(), WIDTH_NAME)
              << " | " << formatTableCell(student.studyFormStr(), WIDTH_FORM)
              << " | " << formatTableCell(formatCreditsList(student), WIDTH_CREDITS)
              << " | " << formatTableCell(formatExamsList(student), WIDTH_EXAMS)
              << " | " << formatTableCell(formatDoubleValue(avgGrade), WIDTH_AVG)
              << " | " << formatTableCell(pubStr, WIDTH_PUBLIC)
              << " |" << std::endl;
}

void printStudentsTable(const std::vector<Student>& students, const std::string& titleText) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << std::endl;
        return;
    }
    std::string separator(STUDENTS_TABLE_LINE_LEN, '-');
    std::cout << titleText << std::endl << separator << std::endl;
    std::cout << "| " << formatTableCell(HDR_COL_NUM, WIDTH_NUM)
              << " | " << formatTableCell(HDR_COL_GROUP, WIDTH_GROUP)
              << " | " << formatTableCell(HDR_COL_NAME, WIDTH_NAME)
              << " | " << formatTableCell(HDR_COL_FORM, WIDTH_FORM)
              << " | " << formatTableCell(HDR_COL_CREDITS, WIDTH_CREDITS)
              << " | " << formatTableCell(HDR_COL_EXAMS, WIDTH_EXAMS)
              << " | " << formatTableCell(HDR_COL_AVG, WIDTH_AVG)
              << " | " << formatTableCell(HDR_COL_PUBLIC, WIDTH_PUBLIC)
              << " |" << std::endl << separator << std::endl;
    int rowNumber = 1;
    for (const auto& student : students) {
        printSingleStudentRow(student, rowNumber);
        ++rowNumber;
    }
    std::cout << separator << std::endl;
}

// Ввод зачетов по пяти предметам с клавиатуры
static void inputStudentCredits(Student& student) {
    for (int i = 0; i < COUNT_OF_CREDITS; ++i) {
        std::string prompt = PROMPT_CREDIT_PREFIX + std::to_string(i + 1) + PROMPT_CREDIT_SUFFIX;
        student.setCredit(i, inputIntInRange(prompt, CREDIT_FAILED, CREDIT_PASSED));
    }
}

// Ввод оценок по четырем предметам с клавиатуры
static void inputStudentExams(Student& student) {
    for (int i = 0; i < COUNT_OF_EXAMS; ++i) {
        std::string prompt = PROMPT_EXAM_PREFIX + std::to_string(i + 1) + PROMPT_EXAM_SUFFIX;
        student.setExamGrade(i, inputIntInRange(prompt, MIN_EXAM_GRADE, MAX_EXAM_GRADE));
    }
}

void addStudentRecord(std::vector<Student>& students) {
    Student newStudent;
    newStudent.setGroupNumber(inputValidString(PROMPT_STUDENT_GROUP));
    newStudent.setFullName(inputValidString(PROMPT_STUDENT_NAME));
    newStudent.setStudyForm(inputIntInRange(PROMPT_STUDENT_FORM, STUDY_FORM_PAID, STUDY_FORM_BUDGET));
    inputStudentCredits(newStudent);
    inputStudentExams(newStudent);
    newStudent.setPublicWork(inputIntInRange(PROMPT_PUBLIC_WORK, PUBLIC_WORK_NO, PUBLIC_WORK_YES));
    students.push_back(newStudent);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_STUDENT_ADDED << std::endl;
}

// Выбор порядкового номера записи о студенте с проверкой границ вектора
static int selectStudentIndex(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << std::endl;
        return NOT_FOUND_INDEX;
    }
    printStudentsTable(students, MSG_STUDENTS_LIST_TITLE);
    std::cout << PROMPT_RECORD_NUMBER;
    std::string rawInput = readConsoleLine();
    int chosenNumber = 0;
    if (!tryParseInt(rawInput, chosenNumber)) {
        std::cout << ERR_INVALID_INT << std::endl;
        return NOT_FOUND_INDEX;
    }
    if (chosenNumber == 0) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return NOT_FOUND_INDEX;
    }
    if (!isIntInRange(chosenNumber, 1, static_cast<int>(students.size()))) {
        std::cout << ERR_INDEX_OUT_OF_BOUNDS << std::endl;
        return NOT_FOUND_INDEX;
    }
    // Перевод порядкового номера записи (1..N) в индекс вектора (0..N-1)
    return chosenNumber - 1;
}

// Изменение конкретного поля объекта Student
static void applyStudentFieldEdit(Student& student, int fieldChoice) {
    switch (fieldChoice) {
        case 1:
            student.setGroupNumber(inputValidString(PROMPT_STUDENT_GROUP));
            break;
        case 2:
            student.setFullName(inputValidString(PROMPT_STUDENT_NAME));
            break;
        case 3:
            student.setStudyForm(inputIntInRange(PROMPT_STUDENT_FORM, STUDY_FORM_PAID, STUDY_FORM_BUDGET));
            break;
        case 4:
            inputStudentCredits(student);
            break;
        case 5:
            inputStudentExams(student);
            break;
        case 6:
            student.setPublicWork(inputIntInRange(PROMPT_PUBLIC_WORK, PUBLIC_WORK_NO, PUBLIC_WORK_YES));
            break;
        default:
            break;
    }
}

void editStudentRecord(std::vector<Student>& students) {
    int idx = selectStudentIndex(students);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    std::cout << MENU_EDIT_STUDENT_FIELD_TEXT << std::endl;
    int fieldChoice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 6);
    if (fieldChoice == 0) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return;
    }
    applyStudentFieldEdit(students[idx], fieldChoice);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_STUDENT_UPDATED << std::endl;
}

void deleteStudentRecord(std::vector<Student>& students) {
    int idx = selectStudentIndex(students);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    if (!isActionConfirmed(PROMPT_CONFIRM_DELETE_STUDENT)) {
        std::cout << MSG_ACTION_CANCELLED << std::endl;
        return;
    }
    students.erase(students.begin() + idx);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_STUDENT_DELETED << std::endl;
}
