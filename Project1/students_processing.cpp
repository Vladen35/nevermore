#include "students_processing.h"
#include "students_editor.h"
#include "constants.h"
#include "input_utils.h"

#include <algorithm>
#include <fstream>
#include <iostream>

double calculateStudentScholarship(const Student& student, double baseScholarship) {
    if (student.getStudyForm() != STUDY_FORM_BUDGET) {
        return 0.0;
    }
    if (!isAllCreditsPassed(student)) {
        return 0.0;
    }
    if (student.calculateAverageGrade() <= SCHOLARSHIP_CUTOFF_AVG) {
        return 0.0;
    }
    if (isStudentExcellent(student) && student.getPublicWork() == PUBLIC_WORK_YES) {
        return baseScholarship * (BASE_RATE_FACTOR + BONUS_EXCELLENT_PUBLIC);
    }
    if (isStudentExcellent(student)) {
        return baseScholarship * (BASE_RATE_FACTOR + BONUS_EXCELLENT_ONLY);
    }
    return baseScholarship * BASE_RATE_FACTOR;
}

std::string determineScholarshipCategory(const Student& student) {
    if (student.getStudyForm() != STUDY_FORM_BUDGET) {
        return TEXT_CAT_NOT_BUDGET;
    }
    if (!isAllCreditsPassed(student)) {
        return TEXT_CAT_DEBT;
    }
    if (student.calculateAverageGrade() <= SCHOLARSHIP_CUTOFF_AVG) {
        return TEXT_CAT_LOW_AVG;
    }
    if (isStudentExcellent(student) && student.getPublicWork() == PUBLIC_WORK_YES) {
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
    for (const auto& student : students) {
        if (student.getStudyForm() == STUDY_FORM_BUDGET) {
            budgetList.push_back(student);
        }
    }
    return budgetList;
}

// Вывод одной строки ведомости стипендий в поток вывода
static void writeScholarshipRow(std::ostream& out, const Student& student,
                                int rowNumber, double scholarshipAmount) {
    std::string pubStr = (student.getPublicWork() == PUBLIC_WORK_YES) ? TEXT_PUBLIC_YES : TEXT_PUBLIC_NO;
    double avg = student.calculateAverageGrade();
    out << "| " << formatTableCell(std::to_string(rowNumber), WIDTH_NUM)
        << " | " << formatTableCell(student.getGroupNumber(), WIDTH_GROUP)
        << " | " << formatTableCell(student.getFullName(), WIDTH_NAME)
        << " | " << formatTableCell(formatCreditsList(student), WIDTH_CREDITS)
        << " | " << formatTableCell(formatExamsList(student), WIDTH_EXAMS)
        << " | " << formatTableCell(formatDoubleValue(avg), WIDTH_AVG)
        << " | " << formatTableCell(pubStr, WIDTH_PUBLIC)
        << " | " << formatTableCell(determineScholarshipCategory(student), WIDTH_CATEGORY)
        << " | " << formatTableCell(formatDoubleValue(scholarshipAmount), WIDTH_SCHOLARSHIP)
        << " |" << std::endl;
}

// Формирование полной таблицы расчета стипендии в заданный поток (экран или файл)
static void renderScholarshipReport(std::ostream& out, const std::vector<Student>& budgetStudents,
                                    double baseScholarship) {
    std::string separator(SCHOLARSHIP_TABLE_LINE_LEN, '-');
    out << MSG_SCHOLARSHIP_TITLE << std::endl
        << MSG_BASE_SCHOLARSHIP_INFO << formatDoubleValue(baseScholarship) << std::endl
        << separator << std::endl;
    out << "| " << formatTableCell(HDR_COL_NUM, WIDTH_NUM)
        << " | " << formatTableCell(HDR_COL_GROUP, WIDTH_GROUP)
        << " | " << formatTableCell(HDR_COL_NAME, WIDTH_NAME)
        << " | " << formatTableCell(HDR_COL_CREDITS, WIDTH_CREDITS)
        << " | " << formatTableCell(HDR_COL_EXAMS, WIDTH_EXAMS)
        << " | " << formatTableCell(HDR_COL_AVG, WIDTH_AVG)
        << " | " << formatTableCell(HDR_COL_PUBLIC, WIDTH_PUBLIC)
        << " | " << formatTableCell(HDR_COL_CATEGORY, WIDTH_CATEGORY)
        << " | " << formatTableCell(HDR_COL_SCHOLARSHIP, WIDTH_SCHOLARSHIP)
        << " |" << std::endl << separator << std::endl;
    double totalFund = 0.0;
    int recipientsCount = 0;
    int rowNumber = 1;
    for (const auto& student : budgetStudents) {
        double amount = calculateStudentScholarship(student, baseScholarship);
        totalFund += amount;
        if (amount > 0.0) {
            recipientsCount++;
        }
        writeScholarshipRow(out, student, rowNumber, amount);
        ++rowNumber;
    }
    out << separator << std::endl
        << MSG_RECIPIENTS_COUNT << recipientsCount << std::endl
        << MSG_TOTAL_SCHOLARSHIP_FUND << formatDoubleValue(totalFund) << std::endl;
}

void executeScholarshipCalculation(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << std::endl;
        return;
    }
    std::vector<Student> budgetStudents = collectBudgetStudents(students);
    if (budgetStudents.empty()) {
        std::cout << ERR_NO_BUDGET_STUDENTS << std::endl;
        return;
    }
    double baseScholarship = inputDoubleInRange(PROMPT_BASE_SCHOLARSHIP,
                                                MIN_BASE_SCHOLARSHIP, MAX_BASE_SCHOLARSHIP);
    renderScholarshipReport(std::cout, budgetStudents, baseScholarship);
    std::ofstream reportFile(FILE_OF_REPORT);
    if (reportFile.is_open()) {
        renderScholarshipReport(reportFile, budgetStudents, baseScholarship);
        std::cout << MSG_REPORT_SAVED << FILE_OF_REPORT << std::endl;
    }
}

// Вывод результатов поиска либо сообщения об отсутствии совпадений
static void displayFoundStudents(const std::vector<Student>& foundList) {
    if (foundList.empty()) {
        std::cout << ERR_NOTHING_FOUND << std::endl;
        return;
    }
    printStudentsTable(foundList, MSG_SEARCH_RESULTS_TITLE);
}

void findStudentsByName(const std::vector<Student>& students) {
    std::string query = convertToLowerUtf8(inputValidString(PROMPT_SEARCH_NAME));
    std::vector<Student> found;
    for (const auto& student : students) {
        std::string lowerName = convertToLowerUtf8(student.getFullName());
        if (lowerName.find(query) != std::string::npos) {
            found.push_back(student);
        }
    }
    displayFoundStudents(found);
}

void findStudentsByGroup(const std::vector<Student>& students) {
    std::string groupQuery = convertToLowerUtf8(inputValidString(PROMPT_SEARCH_GROUP));
    std::vector<Student> found;
    for (const auto& student : students) {
        if (convertToLowerUtf8(student.getGroupNumber()) == groupQuery) {
            found.push_back(student);
        }
    }
    displayFoundStudents(found);
}

void findStudentsByStudyForm(const std::vector<Student>& students) {
    int targetForm = inputIntInRange(PROMPT_SEARCH_FORM, STUDY_FORM_PAID, STUDY_FORM_BUDGET);
    std::vector<Student> found;
    for (const auto& student : students) {
        if (student.getStudyForm() == targetForm) {
            found.push_back(student);
        }
    }
    displayFoundStudents(found);
}

void findStudentsByMinAverage(const std::vector<Student>& students) {
    double minAvg = inputDoubleInRange(PROMPT_SEARCH_MIN_AVG, MIN_AVG_INPUT, MAX_AVG_INPUT);
    std::vector<Student> found;
    for (const auto& student : students) {
        if (student.calculateAverageGrade() >= minAvg) {
            found.push_back(student);
        }
    }
    displayFoundStudents(found);
}

// Компаратор для сортировки студентов по Ф.И.О. в алфавитном порядке
static bool isNameBefore(const Student& first, const Student& second) {
    return convertToLowerUtf8(first.getFullName()) < convertToLowerUtf8(second.getFullName());
}

// Компаратор для сортировки студентов по номеру группы
static bool isGroupBefore(const Student& first, const Student& second) {
    if (first.getGroupNumber() != second.getGroupNumber()) {
        return convertToLowerUtf8(first.getGroupNumber()) < convertToLowerUtf8(second.getGroupNumber());
    }
    return isNameBefore(first, second);
}

// Компаратор для сортировки студентов по убыванию среднего балла
static bool isAverageHigher(const Student& first, const Student& second) {
    double avgFirst = first.calculateAverageGrade();
    double avgSecond = second.calculateAverageGrade();
    if (avgFirst != avgSecond) {
        return avgFirst > avgSecond;
    }
    return isNameBefore(first, second);
}

// Компаратор для сортировки студентов по возрастанию среднего балла
static bool isAverageLower(const Student& first, const Student& second) {
    double avgFirst = first.calculateAverageGrade();
    double avgSecond = second.calculateAverageGrade();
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
