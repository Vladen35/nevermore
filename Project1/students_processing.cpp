#include "students_processing.h"
#include "students_editor.h"
#include "constants.h"
#include "input_utils.h"

#include <iostream>
#include <fstream>
#include <algorithm>

double calculateStudentScholarship(const Student& student, double baseScholarship) {
    if (student.studyForm != STUDY_FORM_BUDGET) {
        return ZERO_DOUBLE;
    }
    if (!isAllCreditsPassed(student)) {
        return ZERO_DOUBLE;
    }
    if (calculateAverageGrade(student) <= SCHOLARSHIP_CUTOFF_AVG) {
        return ZERO_DOUBLE;
    }
    if (isStudentExcellent(student) && student.publicWork == PUBLIC_WORK_YES) {
        return baseScholarship * (BASE_RATE_FACTOR + BONUS_EXCELLENT_PUBLIC);
    }
    if (isStudentExcellent(student)) {
        return baseScholarship * (BASE_RATE_FACTOR + BONUS_EXCELLENT_ONLY);
    }
    return baseScholarship * BASE_RATE_FACTOR;
}

std::string determineScholarshipCategory(const Student& student) {
    if (student.studyForm != STUDY_FORM_BUDGET) {
        return TEXT_CAT_NOT_BUDGET;
    }
    if (!isAllCreditsPassed(student)) {
        return TEXT_CAT_DEBT;
    }
    if (calculateAverageGrade(student) <= SCHOLARSHIP_CUTOFF_AVG) {
        return TEXT_CAT_LOW_AVG;
    }
    if (isStudentExcellent(student) && student.publicWork == PUBLIC_WORK_YES) {
        return TEXT_CAT_BONUS_50;
    }
    if (isStudentExcellent(student)) {
        return TEXT_CAT_BONUS_25;
    }
    return TEXT_CAT_BASE;
}

// Отбор студентов бюджетной формы обучения в отдельный вектор
static std::vector<Student> collectBudgetStudents(const std::vector<Student>& students) {
    std::vector<Student> budgetList;
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        if (students[i].studyForm == STUDY_FORM_BUDGET) {
            budgetList.push_back(students[i]);
        }
    }
    return budgetList;
}

// Вывод одной строки ведомости стипендий в поток вывода
static void writeScholarshipRow(std::ostream& out, const Student& student,
                                int rowNumber, double scholarshipAmount) {
    std::string pubStr = (student.publicWork == PUBLIC_WORK_YES) ? TEXT_PUBLIC_YES : TEXT_PUBLIC_NO;
    double avg = calculateAverageGrade(student);
    out << TABLE_LEFT_BORDER << formatTableCell(std::to_string(rowNumber), WIDTH_NUM)
        << TABLE_COL_SEP << formatTableCell(student.groupNumber, WIDTH_GROUP)
        << TABLE_COL_SEP << formatTableCell(student.fullName, WIDTH_NAME)
        << TABLE_COL_SEP << formatTableCell(formatCreditsList(student), WIDTH_CREDITS)
        << TABLE_COL_SEP << formatTableCell(formatExamsList(student), WIDTH_EXAMS)
        << TABLE_COL_SEP << formatTableCell(formatDoubleValue(avg), WIDTH_AVG)
        << TABLE_COL_SEP << formatTableCell(pubStr, WIDTH_PUBLIC)
        << TABLE_COL_SEP << formatTableCell(determineScholarshipCategory(student), WIDTH_CATEGORY)
        << TABLE_COL_SEP << formatTableCell(formatDoubleValue(scholarshipAmount), WIDTH_SCHOLARSHIP)
        << TABLE_RIGHT_BORDER << NEWLINE_STR;
}

// Формирование полной таблицы расчета стипендии в заданный поток (экран или файл)
static void renderScholarshipReport(std::ostream& out, const std::vector<Student>& budgetStudents,
                                    double baseScholarship) {
    std::string separator(SCHOLARSHIP_TABLE_LINE_LEN, TABLE_FILL_CHAR);
    out << MSG_SCHOLARSHIP_TITLE << NEWLINE_STR
        << MSG_BASE_SCHOLARSHIP_INFO << formatDoubleValue(baseScholarship) << NEWLINE_STR
        << separator << NEWLINE_STR;
    out << TABLE_LEFT_BORDER << formatTableCell(HDR_COL_NUM, WIDTH_NUM)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_GROUP, WIDTH_GROUP)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_NAME, WIDTH_NAME)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_CREDITS, WIDTH_CREDITS)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_EXAMS, WIDTH_EXAMS)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_AVG, WIDTH_AVG)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_PUBLIC, WIDTH_PUBLIC)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_CATEGORY, WIDTH_CATEGORY)
        << TABLE_COL_SEP << formatTableCell(HDR_COL_SCHOLARSHIP, WIDTH_SCHOLARSHIP)
        << TABLE_RIGHT_BORDER << NEWLINE_STR << separator << NEWLINE_STR;
    double totalFund = ZERO_DOUBLE;
    int recipientsCount = ZERO_INDEX;
    for (size_t i = ZERO_INDEX; i < budgetStudents.size(); ++i) {
        double amount = calculateStudentScholarship(budgetStudents[i], baseScholarship);
        totalFund += amount;
        if (amount > ZERO_DOUBLE) {
            recipientsCount++;
        }
        writeScholarshipRow(out, budgetStudents[i], static_cast<int>(i) + FIRST_NUMBER, amount);
    }
    out << separator << NEWLINE_STR
        << MSG_RECIPIENTS_COUNT << recipientsCount << NEWLINE_STR
        << MSG_TOTAL_SCHOLARSHIP_FUND << formatDoubleValue(totalFund) << NEWLINE_STR;
}

void executeScholarshipCalculation(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << NEWLINE_STR;
        return;
    }
    std::vector<Student> budgetStudents = collectBudgetStudents(students);
    if (budgetStudents.empty()) {
        std::cout << ERR_NO_BUDGET_STUDENTS << NEWLINE_STR;
        return;
    }
    double baseScholarship = inputDoubleInRange(PROMPT_BASE_SCHOLARSHIP,
                                                MIN_BASE_SCHOLARSHIP, MAX_BASE_SCHOLARSHIP);
    renderScholarshipReport(std::cout, budgetStudents, baseScholarship);
    std::ofstream reportFile(FILE_OF_REPORT);
    if (reportFile.is_open()) {
        renderScholarshipReport(reportFile, budgetStudents, baseScholarship);
        std::cout << MSG_REPORT_SAVED << FILE_OF_REPORT << NEWLINE_STR;
    }
}

// Вывод результатов поиска либо сообщения об отсутствии совпадений
static void displayFoundStudents(const std::vector<Student>& foundList) {
    if (foundList.empty()) {
        std::cout << ERR_NOTHING_FOUND << NEWLINE_STR;
        return;
    }
    printStudentsTable(foundList, MSG_SEARCH_RESULTS_TITLE);
}

void findStudentsByName(const std::vector<Student>& students) {
    std::string query = convertToLowerUtf8(inputValidString(PROMPT_SEARCH_NAME));
    std::vector<Student> found;
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        std::string lowerName = convertToLowerUtf8(students[i].fullName);
        if (lowerName.find(query) != std::string::npos) {
            found.push_back(students[i]);
        }
    }
    displayFoundStudents(found);
}

void findStudentsByGroup(const std::vector<Student>& students) {
    std::string groupQuery = convertToLowerUtf8(inputValidString(PROMPT_SEARCH_GROUP));
    std::vector<Student> found;
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        if (convertToLowerUtf8(students[i].groupNumber) == groupQuery) {
            found.push_back(students[i]);
        }
    }
    displayFoundStudents(found);
}

void findStudentsByStudyForm(const std::vector<Student>& students) {
    int targetForm = inputIntInRange(PROMPT_SEARCH_FORM, STUDY_FORM_PAID, STUDY_FORM_BUDGET);
    std::vector<Student> found;
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        if (students[i].studyForm == targetForm) {
            found.push_back(students[i]);
        }
    }
    displayFoundStudents(found);
}

void findStudentsByMinAverage(const std::vector<Student>& students) {
    double minAvg = inputDoubleInRange(PROMPT_SEARCH_MIN_AVG, MIN_AVG_INPUT, MAX_AVG_INPUT);
    std::vector<Student> found;
    for (size_t i = ZERO_INDEX; i < students.size(); ++i) {
        if (calculateAverageGrade(students[i]) >= minAvg) {
            found.push_back(students[i]);
        }
    }
    displayFoundStudents(found);
}

// Компаратор для сортировки студентов по Ф.И.О. в алфавитном порядке
static bool isNameBefore(const Student& first, const Student& second) {
    return convertToLowerUtf8(first.fullName) < convertToLowerUtf8(second.fullName);
}

// Компаратор для сортировки студентов по номеру группы
static bool isGroupBefore(const Student& first, const Student& second) {
    if (first.groupNumber != second.groupNumber) {
        return convertToLowerUtf8(first.groupNumber) < convertToLowerUtf8(second.groupNumber);
    }
    return isNameBefore(first, second);
}

// Компаратор для сортировки студентов по убыванию среднего балла
static bool isAverageHigher(const Student& first, const Student& second) {
    double avgFirst = calculateAverageGrade(first);
    double avgSecond = calculateAverageGrade(second);
    if (avgFirst != avgSecond) {
        return avgFirst > avgSecond;
    }
    return isNameBefore(first, second);
}

// Компаратор для сортировки студентов по возрастанию среднего балла
static bool isAverageLower(const Student& first, const Student& second) {
    double avgFirst = calculateAverageGrade(first);
    double avgSecond = calculateAverageGrade(second);
    if (avgFirst != avgSecond) {
        return avgFirst < avgSecond;
    }
    return isNameBefore(first, second);
}

void sortStudentsByName(const std::vector<Student>& students) {
    std::vector<Student> sortedCopy = students;
    std::sort(sortedCopy.begin(), sortedCopy.end(), isNameBefore);
    printStudentsTable(sortedCopy, MSG_SORTED_RESULTS_TITLE);
}

void sortStudentsByGroup(const std::vector<Student>& students) {
    std::vector<Student> sortedCopy = students;
    std::sort(sortedCopy.begin(), sortedCopy.end(), isGroupBefore);
    printStudentsTable(sortedCopy, MSG_SORTED_RESULTS_TITLE);
}

void sortStudentsByAverageDesc(const std::vector<Student>& students) {
    std::vector<Student> sortedCopy = students;
    std::sort(sortedCopy.begin(), sortedCopy.end(), isAverageHigher);
    printStudentsTable(sortedCopy, MSG_SORTED_RESULTS_TITLE);
}

void sortStudentsByAverageAsc(const std::vector<Student>& students) {
    std::vector<Student> sortedCopy = students;
    std::sort(sortedCopy.begin(), sortedCopy.end(), isAverageLower);
    printStudentsTable(sortedCopy, MSG_SORTED_RESULTS_TITLE);
}
