#include "menus.h"
#include "constants.h"
#include "input_utils.h"
#include "accounts_module.h"
#include "students_editor.h"
#include "students_processing.h"

#include <iostream>

void runSearchMenu(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << std::endl;
        return;
    }
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_SEARCH_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 4);
        switch (choice) {
            case 1:
                findStudentsByName(students);
                break;
            case 2:
                findStudentsByGroup(students);
                break;
            case 3:
                findStudentsByStudyForm(students);
                break;
            case 4:
                findStudentsByMinAverage(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runSortMenu(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << std::endl;
        return;
    }
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_SORT_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 4);
        switch (choice) {
            case 1:
                sortStudentsByName(students);
                break;
            case 2:
                sortStudentsByGroup(students);
                break;
            case 3:
                sortStudentsByAverageDesc(students);
                break;
            case 4:
                sortStudentsByAverageAsc(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runAdminAccountsMenu(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_ACCOUNTS_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 5);
        switch (choice) {
            case 1:
                printAccountsTable(accounts);
                break;
            case 2:
                addAccountByAdmin(accounts);
                break;
            case 3:
                editAccountByAdmin(accounts, currentAdminLogin);
                break;
            case 4:
                deleteAccountByAdmin(accounts, currentAdminLogin);
                break;
            case 5:
                changeAccountStatusByAdmin(accounts, currentAdminLogin);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runAdminEditMenu(std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_EDIT_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 4);
        switch (choice) {
            case 1:
                printStudentsTable(students, MSG_STUDENTS_LIST_TITLE);
                break;
            case 2:
                addStudentRecord(students);
                break;
            case 3:
                editStudentRecord(students);
                break;
            case 4:
                deleteStudentRecord(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runAdminProcessMenu(const std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_PROCESS_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 3);
        switch (choice) {
            case 1:
                executeScholarshipCalculation(students);
                break;
            case 2:
                runSearchMenu(students);
                break;
            case 3:
                runSortMenu(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runAdminDataMenu(std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_DATA_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 2);
        switch (choice) {
            case 1:
                runAdminEditMenu(students);
                break;
            case 2:
                runAdminProcessMenu(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runAdminModule(std::vector<Account>& accounts, std::vector<Student>& students,
                    const std::string& currentAdminLogin) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_MAIN_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 2);
        switch (choice) {
            case 1:
                runAdminAccountsMenu(accounts, currentAdminLogin);
                break;
            case 2:
                runAdminDataMenu(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

void runUserModule(const std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_USER_MAIN_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 4);
        switch (choice) {
            case 1:
                printStudentsTable(students, MSG_STUDENTS_LIST_TITLE);
                break;
            case 2:
                executeScholarshipCalculation(students);
                break;
            case 3:
                runSearchMenu(students);
                break;
            case 4:
                runSortMenu(students);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}

// Переход в модуль администратора или пользователя после успешной авторизации
static void dispatchAuthorizedSession(std::vector<Account>& accounts,
                                      std::vector<Student>& students, int accountIndex) {
    std::string activeLogin = accounts[accountIndex].getLogin();
    if (accounts[accountIndex].isAdmin()) {
        runAdminModule(accounts, students, activeLogin);
    } else {
        runUserModule(students);
    }
}

void runAuthorizationLoop(std::vector<Account>& accounts, std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_AUTH_TEXT << std::endl;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, 0, 2);
        switch (choice) {
            case 1: {
                int loggedIndex = authenticateUser(accounts);
                if (loggedIndex != NOT_FOUND_INDEX) {
                    dispatchAuthorizedSession(accounts, students, loggedIndex);
                }
                break;
            }
            case 2:
                registerNewUser(accounts);
                break;
            default:
                flagExit = true;
                break;
        }
    }
}
