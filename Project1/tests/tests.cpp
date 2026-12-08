#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#include "../accounts_module.h"
#include "../constants.h"
#include "../file_manager.h"
#include "../input_utils.h"
#include "../structures.h"
#include "../students_editor.h"
#include "../students_processing.h"

static bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

static Student makeStudent(const std::string& group, const std::string& name, int form,
                           const int credits[COUNT_OF_CREDITS], const int grades[COUNT_OF_EXAMS],
                           int publicWork) {
    Student s;
    assert(s.setGroupNumber(group));
    assert(s.setFullName(name));
    assert(s.setStudyForm(form));
    for (int i = 0; i < COUNT_OF_CREDITS; ++i) {
        assert(s.setCredit(i, credits[i]));
    }
    for (int j = 0; j < COUNT_OF_EXAMS; ++j) {
        assert(s.setExamGrade(j, grades[j]));
    }
    assert(s.setPublicWork(publicWork));
    return s;
}

static void testInputValidation() {
    assert(trimWhitespace("  hello \t\r\n") == "hello");
    assert(trimWhitespace("   ") == "");

    assert(isIntegerNumeric("42"));
    assert(isIntegerNumeric(" -15 "));
    assert(!isIntegerNumeric(""));
    assert(!isIntegerNumeric("12abc"));
    assert(!isIntegerNumeric("3.14"));
    assert(!isIntegerNumeric("99999999999999999999999"));

    int intVal = 0;
    assert(tryParseInt(" 10 ", intVal) && intVal == 10);
    assert(!tryParseInt("10x", intVal));

    assert(isDoubleNumeric("1455.50"));
    assert(isDoubleNumeric("1455,50"));
    assert(isDoubleNumeric(" 5 "));
    assert(!isDoubleNumeric("1.2.3"));
    assert(!isDoubleNumeric("nan"));
    assert(!isDoubleNumeric("inf"));
    assert(!isDoubleNumeric("abc"));

    double dblVal = 0.0;
    assert(tryParseDouble("9,75", dblVal) && approxEqual(dblVal, 9.75));
    assert(!tryParseDouble("9..5", dblVal));

    assert(isIntInRange(5, 1, 10));
    assert(!isIntInRange(0, 1, 10));
    assert(isDoubleInRange(5.0, 1.0, 10.0));
    assert(!isDoubleInRange(10.1, 1.0, 10.0));

    assert(isValidFieldText("Иванов И.И."));
    assert(!isValidFieldText(""));
    assert(!isValidFieldText("bad|field"));

    assert(convertToLowerUtf8("Admin_Test") == "admin_test");
    assert(convertToLowerUtf8("ПЕТРОВ Ё.И.") == "петров ё.и.");
    assert(countUtf8Chars("Привет") == 6);
}

static void testClassesAndScholarship() {
    Account admin("admin", "secret", ROLE_ADMIN, STATUS_ACTIVE);
    assert(admin.isAdmin());
    assert(admin.isActive());
    assert(!admin.setRole(99));
    assert(!admin.setStatus(-1));
    assert(!admin.setLogin("bad|login"));

    int allPass[COUNT_OF_CREDITS] = {1, 1, 1, 1, 1};
    int oneFail[COUNT_OF_CREDITS] = {1, 1, 0, 1, 1};

    int gradesExcellent[COUNT_OF_EXAMS] = {10, 9, 10, 10};
    int gradesRegular[COUNT_OF_EXAMS] = {8, 7, 8, 9};
    int gradesLow[COUNT_OF_EXAMS] = {5, 5, 5, 5};

    double base = 1000.0;

    Student excPub = makeStudent("БПИ-23-01", "Петров И.С.", STUDY_FORM_BUDGET,
                                 allPass, gradesExcellent, PUBLIC_WORK_YES);
    assert(excPub.studyFormStr() == TEXT_FORM_BUDGET);
    assert(approxEqual(excPub.calculateAverageGrade(), 9.75));
    assert(isAllCreditsPassed(excPub));
    assert(isStudentExcellent(excPub));
    assert(approxEqual(calculateStudentScholarship(excPub, base), 1500.0));
    assert(determineScholarshipCategory(excPub) == TEXT_CAT_BONUS_50);

    Student excOnly = makeStudent("БПИ-23-01", "Иванов А.А.", STUDY_FORM_BUDGET,
                                  allPass, gradesExcellent, PUBLIC_WORK_NO);
    assert(approxEqual(calculateStudentScholarship(excOnly, base), 1250.0));
    assert(determineScholarshipCategory(excOnly) == TEXT_CAT_BONUS_25);

    Student regular = makeStudent("БПИ-23-02", "Сидоров Д.К.", STUDY_FORM_BUDGET,
                                  allPass, gradesRegular, PUBLIC_WORK_NO);
    assert(approxEqual(calculateStudentScholarship(regular, base), 1000.0));
    assert(determineScholarshipCategory(regular) == TEXT_CAT_BASE);

    Student lowAvg = makeStudent("БИВТ-23-01", "Антонов М.Р.", STUDY_FORM_BUDGET,
                                 allPass, gradesLow, PUBLIC_WORK_YES);
    assert(approxEqual(lowAvg.calculateAverageGrade(), 5.0));
    assert(approxEqual(calculateStudentScholarship(lowAvg, base), 0.0));
    assert(determineScholarshipCategory(lowAvg) == TEXT_CAT_LOW_AVG);

    Student debt = makeStudent("БПИ-23-01", "Смирнова О.Н.", STUDY_FORM_BUDGET,
                               oneFail, gradesExcellent, PUBLIC_WORK_YES);
    assert(!isAllCreditsPassed(debt));
    assert(approxEqual(calculateStudentScholarship(debt, base), 0.0));
    assert(determineScholarshipCategory(debt) == TEXT_CAT_DEBT);

    Student paid = makeStudent("БПИ-23-03", "Козлов П.П.", STUDY_FORM_PAID,
                               allPass, gradesExcellent, PUBLIC_WORK_YES);
    assert(paid.studyFormStr() == TEXT_FORM_PAID);
    assert(approxEqual(calculateStudentScholarship(paid, base), 0.0));
    assert(determineScholarshipCategory(paid) == TEXT_CAT_NOT_BUDGET);
}

static void testLoginUniquenessCaseInsensitive() {
    std::vector<Account> accounts;
    accounts.emplace_back("Admin", "pass1", ROLE_ADMIN, STATUS_ACTIVE);
    accounts.emplace_back("StudentUser", "pass2", ROLE_USER, STATUS_ACTIVE);

    assert(!isLoginUnique(accounts, "admin"));
    assert(!isLoginUnique(accounts, "ADMIN"));
    assert(!isLoginUnique(accounts, "studentuser"));
    assert(isLoginUnique(accounts, "other_user"));

    assert(findAccountIndexByLogin(accounts, "aDmIn") == 0);
    assert(findAccountIndexByLogin(accounts, "STUDENTUSER") == 1);
    assert(findAccountIndexByLogin(accounts, "unknown") == NOT_FOUND_INDEX);
}

static void testLoadAndSave() {
    const std::string accFile = "test_accounts_tmp.txt";
    const std::string studFile = "test_students_tmp.txt";

    std::vector<Account> accounts = {
        Account("admin", "admin123", ROLE_ADMIN, STATUS_ACTIVE),
        Account("user1", "pass1", ROLE_USER, STATUS_PENDING)
    };
    saveAccountsToFile(accFile, accounts);
    std::vector<Account> loadedAccounts = loadAccountsFromFile(accFile);
    assert(loadedAccounts.size() == 2);
    assert(loadedAccounts[0].getLogin() == "admin");
    assert(loadedAccounts[0].isAdmin());
    assert(loadedAccounts[1].getLogin() == "user1");
    assert(loadedAccounts[1].getStatus() == STATUS_PENDING);
    std::remove(accFile.c_str());

    int credits[COUNT_OF_CREDITS] = {1, 1, 1, 1, 1};
    int grades[COUNT_OF_EXAMS] = {9, 9, 10, 9};
    std::vector<Student> students = {
        makeStudent("БПИ-23-01", "Иванов А.А.", STUDY_FORM_BUDGET, credits, grades, PUBLIC_WORK_NO)
    };
    saveStudentsToFile(studFile, students);
    std::vector<Student> loadedStudents = loadStudentsFromFile(studFile);
    assert(loadedStudents.size() == 1);
    assert(loadedStudents[0].getGroupNumber() == "БПИ-23-01");
    assert(loadedStudents[0].getFullName() == "Иванов А.А.");
    assert(loadedStudents[0].getStudyForm() == STUDY_FORM_BUDGET);
    assert(approxEqual(loadedStudents[0].calculateAverageGrade(), 9.25));
    std::remove(studFile.c_str());
}

int main() {
    testInputValidation();
    testClassesAndScholarship();
    testLoginUniquenessCaseInsensitive();
    testLoadAndSave();
    std::cout << "All unit tests passed successfully!" << std::endl;
    return 0;
}
