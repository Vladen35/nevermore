#include "students_editor.h"
#include "constants.h"
#include "input_utils.h"
#include "file_manager.h"

#include <iostream>

double calculateAverageGrade(const Student& student) {
    int sumOfGrades = ZERO_INDEX;
    for (int i = ZERO_INDEX; i < COUNT_OF_EXAMS; ++i) {
        sumOfGrades += student.examGrades[i];
    }
    return static_cast<double>(sumOfGrades) / static_cast<double>(COUNT_OF_EXAMS);
}

bool isAllCreditsPassed(const Student& student) {
    for (int i = ZERO_INDEX; i < COUNT_OF_CREDITS; ++i) {
        if (student.credits[i] != CREDIT_PASSED) {
            return false;
        }
    }
    return true;
}

bool isStudentExcellent(const Student& student) {
    for (int i = ZERO_INDEX; i < COUNT_OF_EXAMS; ++i) {
        if (student.examGrades[i] < EXCELLENT_MIN_GRADE) {
            return false;
        }
    }
    return true;
}

std::string formatCreditsList(const Student& student) {
    std::string text = EMPTY_STRING;
    for (int i = ZERO_INDEX; i < COUNT_OF_CREDITS; ++i) {
        if (i > ZERO_INDEX) {
            text += CREDIT_SEPARATOR;
        }
        text += (student.credits[i] == CREDIT_PASSED) ? TEXT_CREDIT_PASS : TEXT_CREDIT_FAIL;
    }
    return text;
}

std::string formatExamsList(const Student& student) {
    std::string text = EMPTY_STRING;
    for (int i = ZERO_INDEX; i < COUNT_OF_EXAMS; ++i) {
        if (i > ZERO_INDEX) {
            text += GRADE_SEPARATOR;
        }
        text += std::to_string(student.examGrades[i]);
    }
    return text;
}

// Печать одной строки с данными студента в общей таблице
static void printSingleStudentRow(const Student& student, int rowNumber) {
    std::string formStr = (student.studyForm == STUDY_FORM_BUDGET) ? TEXT_FORM_BUDGET : TEXT_FORM_PAID;
    std::string pubStr = (student.publicWork == PUBLIC_WORK_YES) ? TEXT_PUBLIC_YES : TEXT_PUBLIC_NO;
    double avgGrade = calculateAverageGrade(student);
    std::cout << TABLE_LEFT_BORDER << formatTableCell(std::to_string(rowNumber), WIDTH_NUM)
              << TABLE_COL_SEP << formatTableCell(student.groupNumber, WIDTH_GROUP)
              << TABLE_COL_SEP << formatTableCell(student.fullName, WIDTH_NAME)
              << TABLE_COL_SEP << formatTableCell(formStr, WIDTH_FORM)
              << TABLE_COL_SEP << formatTableCell(formatCreditsList(student), WIDTH_CREDITS)
              << TABLE_COL_SEP << formatTableCell(formatExamsList(student), WIDTH_EXAMS)
              << TABLE_COL_SEP << formatTableCell(formatDoubleValue(avgGrade), WIDTH_AVG)
              << TABLE_COL_SEP << formatTableCell(pubStr, WIDTH_PUBLIC)
              << TABLE_RIGHT_BORDER << NEWLINE_STR;
}

void printStudentsTable(const std::vector<Student>& students, const std::string& titleText) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << NEWLINE_STR;
        return;
    }
    std::string separator(STUDENTS_TABLE_LINE_LEN, TABLE_FILL_CHAR);
    std::cout << titleText << NEWLINE_STR << separator << NEWLINE_STR;
    std::cout << TABLE_LEFT_BORDER << formatTableCell(HDR_COL_NUM, WIDTH_NUM)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_GROUP, WIDTH_GROUP)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_NAME, WIDTH_NAME)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_FORM, WIDTH_FORM)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_CREDITS, WIDTH_CREDITS)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_EXAMS, WIDTH_EXAMS)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_AVG, WIDTH_AVG)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_PUBLIC, WIDTH_PUBLIC)
              << TABLE_RIGHT_BORDER << NEWLINE_STR << separator << NEWLINE_STR;
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        printSingleStudentRow(students[i], static_cast<int>(i) + FIRST_NUMBER);
    }
    std::cout << separator << NEWLINE_STR;
}

// Ввод зачетов по пяти предметам с клавиатуры
static void inputStudentCredits(Student& student) {
    for (int i = ZERO_INDEX; i < COUNT_OF_CREDITS; ++i) {
        std::string prompt = PROMPT_CREDIT_PREFIX + std::to_string(i + FIRST_NUMBER) + PROMPT_CREDIT_SUFFIX;
        student.credits[i] = inputIntInRange(prompt, CREDIT_FAILED, CREDIT_PASSED);
    }
}

// Ввод оценок по четырем предметам с клавиатуры
static void inputStudentExams(Student& student) {
    for (int i = ZERO_INDEX; i < COUNT_OF_EXAMS; ++i) {
        std::string prompt = PROMPT_EXAM_PREFIX + std::to_string(i + FIRST_NUMBER) + PROMPT_EXAM_SUFFIX;
        student.examGrades[i] = inputIntInRange(prompt, MIN_EXAM_GRADE, MAX_EXAM_GRADE);
    }
}

void addStudentRecord(std::vector<Student>& students) {
    Student newStudent;
    newStudent.groupNumber = inputValidString(PROMPT_STUDENT_GROUP);
    newStudent.fullName = inputValidString(PROMPT_STUDENT_NAME);
    newStudent.studyForm = inputIntInRange(PROMPT_STUDENT_FORM, STUDY_FORM_PAID, STUDY_FORM_BUDGET);
    inputStudentCredits(newStudent);
    inputStudentExams(newStudent);
    newStudent.publicWork = inputIntInRange(PROMPT_PUBLIC_WORK, PUBLIC_WORK_NO, PUBLIC_WORK_YES);
    students.push_back(newStudent);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_STUDENT_ADDED << NEWLINE_STR;
}

// Выбор порядкового номера записи о студенте с проверкой границ вектора
static int selectStudentIndex(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    printStudentsTable(students, MSG_STUDENTS_LIST_TITLE);
    std::cout << PROMPT_RECORD_NUMBER;
    std::string rawInput = readConsoleLine();
    if (!isIntegerNumeric(rawInput)) {
        std::cout << ERR_INVALID_INT << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    int chosenNumber = std::stoi(trimWhitespace(rawInput));
    if (chosenNumber == MENU_EXIT) {
        std::cout << MSG_ACTION_CANCELLED << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    if (!isIntInRange(chosenNumber, FIRST_NUMBER, static_cast<int>(students.size()))) {
        std::cout << ERR_INDEX_OUT_OF_BOUNDS << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    return chosenNumber - FIRST_NUMBER;
}

// Изменение конкретного поля структуры Student
static void applyStudentFieldEdit(Student& student, int fieldChoice) {
    if (fieldChoice == MENU_ITEM_ONE) {
        student.groupNumber = inputValidString(PROMPT_STUDENT_GROUP);
    } else if (fieldChoice == MENU_ITEM_TWO) {
        student.fullName = inputValidString(PROMPT_STUDENT_NAME);
    } else if (fieldChoice == MENU_ITEM_THREE) {
        student.studyForm = inputIntInRange(PROMPT_STUDENT_FORM, STUDY_FORM_PAID, STUDY_FORM_BUDGET);
    } else if (fieldChoice == MENU_ITEM_FOUR) {
        inputStudentCredits(student);
    } else if (fieldChoice == MENU_ITEM_FIVE) {
        inputStudentExams(student);
    } else if (fieldChoice == MENU_ITEM_SIX) {
        student.publicWork = inputIntInRange(PROMPT_PUBLIC_WORK, PUBLIC_WORK_NO, PUBLIC_WORK_YES);
    }
}

void editStudentRecord(std::vector<Student>& students) {
    int idx = selectStudentIndex(students);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    std::cout << MENU_EDIT_STUDENT_FIELD_TEXT << NEWLINE_STR;
    int fieldChoice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_SIX);
    if (fieldChoice == MENU_EXIT) {
        std::cout << MSG_ACTION_CANCELLED << NEWLINE_STR;
        return;
    }
    applyStudentFieldEdit(students[idx], fieldChoice);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_STUDENT_UPDATED << NEWLINE_STR;
}

void deleteStudentRecord(std::vector<Student>& students) {
    int idx = selectStudentIndex(students);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    if (!isActionConfirmed(PROMPT_CONFIRM_DELETE_STUDENT)) {
        std::cout << MSG_ACTION_CANCELLED << NEWLINE_STR;
        return;
    }
    students.erase(students.begin() + idx);
    saveStudentsToFile(FILE_OF_STUDENTS, students);
    std::cout << MSG_STUDENT_DELETED << NEWLINE_STR;
}
