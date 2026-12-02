#include "menus.h"
#include "constants.h"
#include "input_utils.h"
#include "accounts_module.h"
#include "students_editor.h"
#include "students_processing.h"

#include <iostream>

void runSearchMenu(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << NEWLINE_STR;
        return;
    }
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_SEARCH_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_FOUR);
        if (choice == MENU_ITEM_ONE) {
            findStudentsByName(students);
        } else if (choice == MENU_ITEM_TWO) {
            findStudentsByGroup(students);
        } else if (choice == MENU_ITEM_THREE) {
            findStudentsByStudyForm(students);
        } else if (choice == MENU_ITEM_FOUR) {
            findStudentsByMinAverage(students);
        } else {
            flagExit = true;
        }
    }
}

void runSortMenu(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << ERR_EMPTY_STUDENTS_LIST << NEWLINE_STR;
        return;
    }
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_SORT_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_FOUR);
        if (choice == MENU_ITEM_ONE) {
            sortStudentsByName(students);
        } else if (choice == MENU_ITEM_TWO) {
            sortStudentsByGroup(students);
        } else if (choice == MENU_ITEM_THREE) {
            sortStudentsByAverageDesc(students);
        } else if (choice == MENU_ITEM_FOUR) {
            sortStudentsByAverageAsc(students);
        } else {
            flagExit = true;
        }
    }
}

void runAdminAccountsMenu(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_ACCOUNTS_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_FIVE);
        if (choice == MENU_ITEM_ONE) {
            printAccountsTable(accounts);
        } else if (choice == MENU_ITEM_TWO) {
            addAccountByAdmin(accounts);
        } else if (choice == MENU_ITEM_THREE) {
            editAccountByAdmin(accounts, currentAdminLogin);
        } else if (choice == MENU_ITEM_FOUR) {
            deleteAccountByAdmin(accounts, currentAdminLogin);
        } else if (choice == MENU_ITEM_FIVE) {
            changeAccountStatusByAdmin(accounts, currentAdminLogin);
        } else {
            flagExit = true;
        }
    }
}

void runAdminEditMenu(std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_EDIT_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_FOUR);
        if (choice == MENU_ITEM_ONE) {
            printStudentsTable(students, MSG_STUDENTS_LIST_TITLE);
        } else if (choice == MENU_ITEM_TWO) {
            addStudentRecord(students);
        } else if (choice == MENU_ITEM_THREE) {
            editStudentRecord(students);
        } else if (choice == MENU_ITEM_FOUR) {
            deleteStudentRecord(students);
        } else {
            flagExit = true;
        }
    }
}

void runAdminProcessMenu(const std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_PROCESS_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_THREE);
        if (choice == MENU_ITEM_ONE) {
            executeScholarshipCalculation(students);
        } else if (choice == MENU_ITEM_TWO) {
            runSearchMenu(students);
        } else if (choice == MENU_ITEM_THREE) {
            runSortMenu(students);
        } else {
            flagExit = true;
        }
    }
}

void runAdminDataMenu(std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_DATA_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_TWO);
        if (choice == MENU_ITEM_ONE) {
            runAdminEditMenu(students);
        } else if (choice == MENU_ITEM_TWO) {
            runAdminProcessMenu(students);
        } else {
            flagExit = true;
        }
    }
}

void runAdminModule(std::vector<Account>& accounts, std::vector<Student>& students,
                    const std::string& currentAdminLogin) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_ADMIN_MAIN_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_TWO);
        if (choice == MENU_ITEM_ONE) {
            runAdminAccountsMenu(accounts, currentAdminLogin);
        } else if (choice == MENU_ITEM_TWO) {
            runAdminDataMenu(students);
        } else {
            flagExit = true;
        }
    }
}

void runUserModule(const std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_USER_MAIN_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_FOUR);
        if (choice == MENU_ITEM_ONE) {
            printStudentsTable(students, MSG_STUDENTS_LIST_TITLE);
        } else if (choice == MENU_ITEM_TWO) {
            executeScholarshipCalculation(students);
        } else if (choice == MENU_ITEM_THREE) {
            runSearchMenu(students);
        } else if (choice == MENU_ITEM_FOUR) {
            runSortMenu(students);
        } else {
            flagExit = true;
        }
    }
}

// Переход в модуль администратора или пользователя после успешной авторизации
static void dispatchAuthorizedSession(std::vector<Account>& accounts,
                                      std::vector<Student>& students, int accountIndex) {
    std::string activeLogin = accounts[accountIndex].login;
    if (accounts[accountIndex].role == ROLE_ADMIN) {
        runAdminModule(accounts, students, activeLogin);
    } else {
        runUserModule(students);
    }
}

void runAuthorizationLoop(std::vector<Account>& accounts, std::vector<Student>& students) {
    bool flagExit = false;
    while (!flagExit) {
        std::cout << MENU_AUTH_TEXT << NEWLINE_STR;
        int choice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_TWO);
        if (choice == MENU_ITEM_ONE) {
            int loggedIndex = authenticateUser(accounts);
            if (loggedIndex != NOT_FOUND_INDEX) {
                dispatchAuthorizedSession(accounts, students, loggedIndex);
            }
        } else if (choice == MENU_ITEM_TWO) {
            registerNewUser(accounts);
        } else {
            flagExit = true;
        }
    }
}
