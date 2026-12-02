#include "accounts_module.h"
#include "constants.h"
#include "input_utils.h"
#include "file_manager.h"

#include <iostream>

// Получение текстового названия роли пользователя
static std::string getRoleDisplayText(int role) {
    return (role == ROLE_ADMIN) ? TEXT_ROLE_ADMIN : TEXT_ROLE_USER;
}

// Получение текстового названия статуса учетной записи
static std::string getStatusDisplayText(int status) {
    if (status == STATUS_ACTIVE) {
        return TEXT_STATUS_ACTIVE;
    }
    if (status == STATUS_BLOCKED) {
        return TEXT_STATUS_BLOCKED;
    }
    return TEXT_STATUS_PENDING;
}

void ensureInitialAdminAccount(std::vector<Account>& accounts) {
    if (!accounts.empty()) {
        return;
    }
    Account initialAdmin;
    initialAdmin.login = DEFAULT_ADMIN_LOGIN;
    initialAdmin.password = DEFAULT_ADMIN_PASSWORD;
    initialAdmin.role = ROLE_ADMIN;
    initialAdmin.status = STATUS_ACTIVE;
    accounts.push_back(initialAdmin);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_FIRST_RUN_NOTICE << NEWLINE_STR;
}

int findAccountIndexByLogin(const std::vector<Account>& accounts, const std::string& login) {
    for (size_t i = ZERO_INDEX; i < accounts.size(); ++i) {
        if (accounts[i].login == login) {
            return static_cast<int>(i);
        }
    }
    return NOT_FOUND_INDEX;
}

bool isLoginUnique(const std::vector<Account>& accounts, const std::string& login) {
    return findAccountIndexByLogin(accounts, login) == NOT_FOUND_INDEX;
}

// Ввод нового уникального логина с проверкой отсутствия дубликатов
static std::string inputUniqueLogin(const std::vector<Account>& accounts) {
    while (true) {
        std::string login = inputValidString(PROMPT_LOGIN);
        if (isLoginUnique(accounts, login)) {
            return login;
        }
        std::cout << ERR_LOGIN_EXISTS << NEWLINE_STR;
    }
}

// Напоминание о необходимости смены стандартного пароля администратора
static void checkDefaultAdminPassword(std::vector<Account>& accounts, int accountIndex) {
    if (accounts[accountIndex].role != ROLE_ADMIN ||
        accounts[accountIndex].password != DEFAULT_ADMIN_PASSWORD) {
        return;
    }
    std::cout << MSG_DEFAULT_PASS_WARNING << NEWLINE_STR;
    if (isActionConfirmed(PROMPT_CHANGE_DEFAULT_PASS)) {
        accounts[accountIndex].password = inputValidString(PROMPT_NEW_PASSWORD);
        saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
        if (accounts[accountIndex].password == DEFAULT_ADMIN_PASSWORD) {
            std::cout << MSG_DEFAULT_PASS_WARNING << NEWLINE_STR;
        } else {
            std::cout << MSG_PASSWORD_CHANGED << NEWLINE_STR;
        }
    } else {
        std::cout << MSG_DEFAULT_PASS_WARNING << NEWLINE_STR;
    }
}

int authenticateUser(std::vector<Account>& accounts) {
    std::string login = inputValidString(PROMPT_LOGIN);
    std::string password = inputValidString(PROMPT_PASSWORD);
    int idx = findAccountIndexByLogin(accounts, login);
    if (idx == NOT_FOUND_INDEX || accounts[idx].password != password) {
        std::cout << ERR_AUTH_INVALID_CREDENTIALS << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    if (accounts[idx].status == STATUS_PENDING) {
        std::cout << ERR_AUTH_PENDING << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    if (accounts[idx].status == STATUS_BLOCKED) {
        std::cout << ERR_AUTH_BLOCKED << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    std::cout << ((accounts[idx].role == ROLE_ADMIN) ? MSG_AUTH_SUCCESS_ADMIN : MSG_AUTH_SUCCESS_USER)
              << NEWLINE_STR;
    checkDefaultAdminPassword(accounts, idx);
    return idx;
}

void registerNewUser(std::vector<Account>& accounts) {
    Account newAccount;
    newAccount.login = inputUniqueLogin(accounts);
    newAccount.password = inputValidString(PROMPT_PASSWORD);
    newAccount.role = ROLE_USER;
    newAccount.status = STATUS_PENDING;
    accounts.push_back(newAccount);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_REG_SUCCESS_PENDING << NEWLINE_STR;
}

void printAccountsTable(const std::vector<Account>& accounts) {
    std::string separator(ACCOUNTS_TABLE_LINE_LEN, TABLE_FILL_CHAR);
    std::cout << MSG_ACCOUNTS_LIST_TITLE << NEWLINE_STR << separator << NEWLINE_STR;
    std::cout << TABLE_LEFT_BORDER << formatTableCell(HDR_COL_NUM, WIDTH_NUM)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_LOGIN, WIDTH_LOGIN)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_PASSWORD, WIDTH_PASSWORD)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_ROLE, WIDTH_ROLE)
              << TABLE_COL_SEP << formatTableCell(HDR_COL_STATUS, WIDTH_STATUS)
              << TABLE_RIGHT_BORDER << NEWLINE_STR << separator << NEWLINE_STR;
    for (size_t i = ZERO_INDEX; i < accounts.size(); ++i) {
        std::cout << TABLE_LEFT_BORDER
                  << formatTableCell(std::to_string(i + FIRST_NUMBER), WIDTH_NUM)
                  << TABLE_COL_SEP << formatTableCell(accounts[i].login, WIDTH_LOGIN)
                  << TABLE_COL_SEP << formatTableCell(accounts[i].password, WIDTH_PASSWORD)
                  << TABLE_COL_SEP << formatTableCell(getRoleDisplayText(accounts[i].role), WIDTH_ROLE)
                  << TABLE_COL_SEP << formatTableCell(getStatusDisplayText(accounts[i].status), WIDTH_STATUS)
                  << TABLE_RIGHT_BORDER << NEWLINE_STR;
    }
    std::cout << separator << NEWLINE_STR;
}

void addAccountByAdmin(std::vector<Account>& accounts) {
    Account newAccount;
    newAccount.login = inputUniqueLogin(accounts);
    newAccount.password = inputValidString(PROMPT_PASSWORD);
    newAccount.role = inputIntInRange(PROMPT_ROLE, ROLE_USER, ROLE_ADMIN);
    newAccount.status = STATUS_ACTIVE;
    accounts.push_back(newAccount);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_ACCOUNT_ADDED << NEWLINE_STR;
}

// Выбор номера учетной записи с проверкой границ массива/вектора
static int selectAccountIndex(const std::vector<Account>& accounts) {
    printAccountsTable(accounts);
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
    if (!isIntInRange(chosenNumber, FIRST_NUMBER, static_cast<int>(accounts.size()))) {
        std::cout << ERR_INDEX_OUT_OF_BOUNDS << NEWLINE_STR;
        return NOT_FOUND_INDEX;
    }
    return chosenNumber - FIRST_NUMBER;
}

// Обновление выбранного поля учетной записи с проверкой прав администратора
static bool isAccountFieldUpdated(std::vector<Account>& accounts, int idx,
                                  int fieldChoice, const std::string& currentAdminLogin) {
    bool isSelf = (accounts[idx].login == currentAdminLogin);
    if ((fieldChoice == MENU_ITEM_ONE || fieldChoice == MENU_ITEM_THREE) && isSelf) {
        std::cout << ERR_ADMIN_SELF_LOGIN_ROLE << NEWLINE_STR;
        return false;
    }
    if (fieldChoice == MENU_ITEM_ONE) {
        accounts[idx].login = inputUniqueLogin(accounts);
    } else if (fieldChoice == MENU_ITEM_TWO) {
        accounts[idx].password = inputValidString(PROMPT_NEW_PASSWORD);
    } else if (fieldChoice == MENU_ITEM_THREE) {
        accounts[idx].role = inputIntInRange(PROMPT_ROLE, ROLE_USER, ROLE_ADMIN);
    }
    return true;
}

void editAccountByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    int idx = selectAccountIndex(accounts);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    std::cout << MENU_EDIT_ACCOUNT_FIELD_TEXT << NEWLINE_STR;
    int fieldChoice = inputIntInRange(PROMPT_MENU_CHOICE, MENU_EXIT, MENU_ITEM_THREE);
    if (fieldChoice == MENU_EXIT) {
        std::cout << MSG_ACTION_CANCELLED << NEWLINE_STR;
        return;
    }
    if (isAccountFieldUpdated(accounts, idx, fieldChoice, currentAdminLogin)) {
        saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
        std::cout << MSG_ACCOUNT_UPDATED << NEWLINE_STR;
    }
}

void deleteAccountByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    int idx = selectAccountIndex(accounts);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    if (accounts[idx].login == currentAdminLogin) {
        std::cout << ERR_ADMIN_SELF_DELETE_BLOCK << NEWLINE_STR;
        return;
    }
    if (!isActionConfirmed(PROMPT_CONFIRM_DELETE_ACCOUNT)) {
        std::cout << MSG_ACTION_CANCELLED << NEWLINE_STR;
        return;
    }
    accounts.erase(accounts.begin() + idx);
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_ACCOUNT_DELETED << NEWLINE_STR;
}

void changeAccountStatusByAdmin(std::vector<Account>& accounts, const std::string& currentAdminLogin) {
    int idx = selectAccountIndex(accounts);
    if (idx == NOT_FOUND_INDEX) {
        return;
    }
    int newStatus = inputIntInRange(PROMPT_STATUS, STATUS_ACTIVE, STATUS_BLOCKED);
    if (accounts[idx].login == currentAdminLogin && newStatus == STATUS_BLOCKED) {
        std::cout << ERR_ADMIN_SELF_DELETE_BLOCK << NEWLINE_STR;
        return;
    }
    accounts[idx].status = newStatus;
    saveAccountsToFile(FILE_OF_ACCOUNTS, accounts);
    std::cout << MSG_STATUS_UPDATED << NEWLINE_STR;
}
